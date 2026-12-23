#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

// Represents a single expense entry.
struct Expense {
    std::string date;
    std::string type;
    double amount;
    std::string description;
};

// Checks if a given day, month, and year form a real calendar date.
bool isValidDate(int day, int month, int year) {
    if (year <= 0 || month < 1 || month > 12 || day < 1) {
        return false;
    }

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (isLeap && month == 2) {
        daysInMonth[1] = 29;
    }

    return day <= daysInMonth[month - 1];
}

// Returns the weekday index (0 = Sunday to 6 = Saturday) for a valid date.
int dayOfWeekIndex(int day, int month, int year) {
    static const int offsets[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};

    if (month < 3) {
        year -= 1;
    }
    return (year + year / 4 - year / 100 + year / 400 + offsets[month - 1] + day) % 7;
}

// Returns the weekday name (Sunday to Saturday) for a valid date.
std::string dayOfWeek(int day, int month, int year) {
    static const char* names[] = {
        "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
    };
    return names[dayOfWeekIndex(day, month, year)];
}

// Checks DD/MM/YYYY format and extracts day, month, and year if valid.
bool parseDate(const std::string& text, int& day, int& month, int& year) {
    if (text.size() != 10 || text[2] != '/' || text[5] != '/') {
        return false;
    }

    for (std::size_t i = 0; i < text.size(); ++i) {
        if (i == 2 || i == 5) {
            continue;
        }
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }

    day = (text[0] - '0') * 10 + (text[1] - '0');
    month = (text[3] - '0') * 10 + (text[4] - '0');
    year = (text[6] - '0') * 1000 + (text[7] - '0') * 100 +
           (text[8] - '0') * 10 + (text[9] - '0');

    return isValidDate(day, month, year);
}

// Prints the main menu options to the console.
void printMenu() {
    std::cout << "\n===== Expense Tracker =====\n"
              << "1. Add expense\n"
              << "2. Show all expenses\n"
              << "3. Show expenses for a month\n"
              << "4. Show expenses for a week\n"
              << "5. Show month total\n"
              << "6. Show week total\n"
              << "7. Add new expense type\n"
              << "8. Exit\n"
              << "Choose: ";
}

// Converts a string to lowercase for case-insensitive comparisons.
std::string toLower(const std::string& text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); ++i) {
        result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));
    }
    return result;
}

// Saves all expense types to types.txt, one per line.
void saveTypes(const std::vector<std::string>& types) {
    std::ofstream file("types.txt");
    if (!file) {
        return;
    }

    for (std::size_t i = 0; i < types.size(); ++i) {
        file << types[i] << '\n';
    }
}

// Loads expense types from types.txt, or sets the default list if missing.
void loadTypes(std::vector<std::string>& types) {
    std::ifstream file("types.txt");
    if (file) {
        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty()) {
                types.push_back(line);
            }
        }
    }

    if (types.empty()) {
        types.push_back("Food");
        types.push_back("Rent");
        types.push_back("Groceries");
        types.push_back("Travel");
        types.push_back("Other");
    }
}

// Asks the user for a new expense type and saves it if valid and not a duplicate.
void addExpenseType(std::vector<std::string>& types) {
    std::string newType;
    while (true) {
        std::cout << "New expense type: ";
        std::getline(std::cin, newType);
        if (newType.empty()) {
            std::cout << "Type cannot be empty. Please try again.\n";
            continue;
        }
if (newType.find(',') != std::string::npos) {
    std::cout << "Type names cannot contain commas.\n";
    continue;
}

        bool exists = false;
        std::string lowerNew = toLower(newType);
        for (std::size_t i = 0; i < types.size(); ++i) {
            if (toLower(types[i]) == lowerNew) {
                exists = true;
                break;
            }
        }

        if (exists) {
            std::cout << "That type already exists. Please try again.\n";
            continue;
        }

        types.push_back(newType);
        saveTypes(types);
        std::cout << "Type added.\n";
        break;
    }
}

// Asks the user for expense details and adds a valid expense to the list.
void addExpense(std::vector<Expense>& expenses, const std::vector<std::string>& types) {
    Expense item;

    int day = 0;
    int month = 0;
    int year = 0;
    while (true) {
        std::cout << "Date (DD/MM/YYYY): ";
        std::getline(std::cin, item.date);
        if (parseDate(item.date, day, month, year)) {
            break;
        }
        std::cout << "Invalid date. Please use DD/MM/YYYY with a real date.\n";
    }

    for (std::size_t i = 0; i < types.size(); ++i) {
        std::cout << (i + 1) << ". " << types[i] << '\n';
    }
    int typeChoice = 0;
    while (true) {
        std::cout << "Choose type (1-" << types.size() << "): ";
        if (std::cin >> typeChoice && typeChoice >= 1 &&
            static_cast<std::size_t>(typeChoice) <= types.size()) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            item.type = types[static_cast<std::size_t>(typeChoice - 1)];
            break;
        }
        std::cout << "Invalid choice. Please enter a number from 1 to " << types.size() << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    while (true) {
        std::cout << "Amount: ";
        if (std::cin >> item.amount && item.amount > 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
        std::cout << "Amount must be more than 0. Please try again.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "Description: ";
    std::getline(std::cin, item.description);

    expenses.push_back(item);
}

// Saves all expenses to expenses.csv, replacing commas in descriptions with spaces.
void saveExpenses(const std::vector<Expense>& expenses) {
    std::ofstream file("expenses.csv");
    if (!file) {
        return;
    }

    for (std::size_t i = 0; i < expenses.size(); ++i) {
        std::string desc = expenses[i].description;
        for (std::size_t j = 0; j < desc.size(); ++j) {
            if (desc[j] == ',') {
                desc[j] = ' ';
            }
        }

        file << expenses[i].date << ","
             << expenses[i].type << ","
             << expenses[i].amount << ","
             << desc << "\n";
    }
}

// Loads expenses from expenses.csv when the program starts.
void loadExpenses(std::vector<Expense>& expenses) {
    std::ifstream file("expenses.csv");
    if (!file) {
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        Expense item;
        std::string amountText;

        std::getline(ss, item.date, ',');
        std::getline(ss, item.type, ',');
        std::getline(ss, amountText, ',');
        std::getline(ss, item.description);

        std::stringstream amountStream(amountText);
        if (!(amountStream >> item.amount)) {
            continue;
        }

        expenses.push_back(item);
    }
}

// Prints all recorded expenses to the console.
void showAllExpenses(const std::vector<Expense>& expenses) {
    for (std::size_t i = 0; i < expenses.size(); ++i) {
        int day = 0;
        int month = 0;
        int year = 0;
        std::string weekday = "Unknown";
        if (parseDate(expenses[i].date, day, month, year)) {
            weekday = dayOfWeek(day, month, year);
        }

        std::cout << expenses[i].date << " | "
                  << weekday << " | "
                  << expenses[i].type << " | "
                  << expenses[i].amount << " | "
                  << expenses[i].description << '\n';
    }
}

// Checks MM/YYYY format and extracts month and year if valid.
bool parseMonthYear(const std::string& text, int& month, int& year) {
    if (text.size() != 7 || text[2] != '/') {
        return false;
    }

    for (std::size_t i = 0; i < text.size(); ++i) {
        if (i == 2) {
            continue;
        }
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }

    month = (text[0] - '0') * 10 + (text[1] - '0');
    year = (text[3] - '0') * 1000 + (text[4] - '0') * 100 +
           (text[5] - '0') * 10 + (text[6] - '0');

    return month >= 1 && month <= 12 && year > 0;
}

// Asks the user for a valid MM/YYYY month and year.
void askMonthYear(int& month, int& year) {
    std::string input;
    while (true) {
        std::cout << "Month (MM/YYYY): ";
        std::getline(std::cin, input);
        if (parseMonthYear(input, month, year)) {
            break;
        }
        std::cout << "Invalid month. Please use MM/YYYY (01 to 12).\n";
    }
}

// Prints all expenses for a user-chosen month.
void showExpensesForMonth(const std::vector<Expense>& expenses) {
    int targetMonth = 0;
    int targetYear = 0;
    askMonthYear(targetMonth, targetYear);

    bool found = false;
    for (std::size_t i = 0; i < expenses.size(); ++i) {
        int day = 0;
        int month = 0;
        int year = 0;
        if (parseDate(expenses[i].date, day, month, year) &&
            month == targetMonth && year == targetYear) {
            std::cout << expenses[i].date << " | "
                      << dayOfWeek(day, month, year) << " | "
                      << expenses[i].type << " | "
                      << expenses[i].amount << " | "
                      << expenses[i].description << '\n';
            found = true;
        }
    }

    if (!found) {
        std::cout << "No expenses found for that month.\n";
    }
}

// Prints the total amount spent in a user-chosen month.
void showMonthTotal(const std::vector<Expense>& expenses) {
    int targetMonth = 0;
    int targetYear = 0;
    askMonthYear(targetMonth, targetYear);

    double total = 0.0;
    for (std::size_t i = 0; i < expenses.size(); ++i) {
        int day = 0;
        int month = 0;
        int year = 0;
        if (parseDate(expenses[i].date, day, month, year) &&
            month == targetMonth && year == targetYear) {
            total += expenses[i].amount;
        }
    }

    std::cout << std::fixed << std::setprecision(2)
              << "Month total: " << total << '\n';
}

// Converts a valid date to a single day number for easy date math.
long toDayNumber(int day, int month, int year) {
    int a = (14 - month) / 12;
    int y = year + 4800 - a;
    int m = month + 12 * a - 3;
    return day + (153L * m + 2) / 5 + 365L * y + y / 4 - y / 100 + y / 400 - 32045;
}

// Converts a day number back to day, month, and year.
void fromDayNumber(long dayNum, int& day, int& month, int& year) {
    long total = dayNum + 32044;
    long century = (4 * total + 3) / 146097;
    long rem = total - (146097 * century) / 4;
    long yr = (4 * rem + 3) / 1461;
    long doy = rem - (1461 * yr) / 4;
    long mo = (5 * doy + 2) / 153;

    day = static_cast<int>(doy - (153 * mo + 2) / 5 + 1);
    month = static_cast<int>(mo + 3 - 12 * (mo / 10));
    year = static_cast<int>(100 * century + yr - 4800 + (mo / 10));
}

// Formats day, month, and year as DD/MM/YYYY.
std::string formatDate(int day, int month, int year) {
    std::ostringstream out;
    if (day < 10) {
        out << '0';
    }
    out << day << '/';
    if (month < 10) {
        out << '0';
    }
    out << month << '/' << year;
    return out.str();
}

// Asks the user for a valid DD/MM/YYYY date.
void askDate(int& day, int& month, int& year) {
    std::string input;
    while (true) {
        std::cout << "Date (DD/MM/YYYY): ";
        std::getline(std::cin, input);
        if (parseDate(input, day, month, year)) {
            break;
        }
        std::cout << "Invalid date. Please use DD/MM/YYYY with a real date.\n";
    }
}

// Finds the Sunday-to-Saturday day range and formatted dates for a given date.
void getWeekRange(int day, int month, int year,
                  long& startNum, long& endNum,
                  std::string& sundayStr, std::string& saturdayStr) {
    int dow = dayOfWeekIndex(day, month, year);
    startNum = toDayNumber(day, month, year) - dow;
    endNum = startNum + 6;

    int sDay = 0, sMonth = 0, sYear = 0;
    int eDay = 0, eMonth = 0, eYear = 0;
    fromDayNumber(startNum, sDay, sMonth, sYear);
    fromDayNumber(endNum, eDay, eMonth, eYear);

    sundayStr = formatDate(sDay, sMonth, sYear);
    saturdayStr = formatDate(eDay, eMonth, eYear);
}

// Prints all expenses in the Sunday-to-Saturday week containing a chosen date.
void showExpensesForWeek(const std::vector<Expense>& expenses) {
    int day = 0, month = 0, year = 0;
    askDate(day, month, year);

    long startNum = 0, endNum = 0;
    std::string sundayStr, saturdayStr;
    getWeekRange(day, month, year, startNum, endNum, sundayStr, saturdayStr);

    std::cout << "Week: " << sundayStr << " to " << saturdayStr << '\n';

    bool found = false;
    for (std::size_t i = 0; i < expenses.size(); ++i) {
        int eDay = 0, eMonth = 0, eYear = 0;
        if (parseDate(expenses[i].date, eDay, eMonth, eYear)) {
            long expNum = toDayNumber(eDay, eMonth, eYear);
            if (expNum >= startNum && expNum <= endNum) {
                std::cout << expenses[i].date << " | "
                          << dayOfWeek(eDay, eMonth, eYear) << " | "
                          << expenses[i].type << " | "
                          << expenses[i].amount << " | "
                          << expenses[i].description << '\n';
                found = true;
            }
        }
    }

    if (!found) {
        std::cout << "No expenses found for that week.\n";
    }
}

// Prints the total amount spent in the Sunday-to-Saturday week containing a chosen date.
void showWeekTotal(const std::vector<Expense>& expenses) {
    int day = 0, month = 0, year = 0;
    askDate(day, month, year);

    long startNum = 0, endNum = 0;
    std::string sundayStr, saturdayStr;
    getWeekRange(day, month, year, startNum, endNum, sundayStr, saturdayStr);

    std::cout << "Week: " << sundayStr << " to " << saturdayStr << '\n';

    double total = 0.0;
    for (std::size_t i = 0; i < expenses.size(); ++i) {
        int eDay = 0, eMonth = 0, eYear = 0;
        if (parseDate(expenses[i].date, eDay, eMonth, eYear)) {
            long expNum = toDayNumber(eDay, eMonth, eYear);
            if (expNum >= startNum && expNum <= endNum) {
                total += expenses[i].amount;
            }
        }
    }

    std::cout << std::fixed << std::setprecision(2)
              << "Week total: " << total << '\n';
}

// Runs the main menu loop until the user chooses to exit.
int main() {
    std::vector<Expense> expenses;
    std::vector<std::string> types;
    loadExpenses(expenses);
    loadTypes(types);
    int choice = 0;

    while (true) {
        printMenu();

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Not built yet\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            addExpense(expenses, types);
            saveExpenses(expenses);
        } else if (choice == 2) {
            showAllExpenses(expenses);
        } else if (choice == 3) {
            showExpensesForMonth(expenses);
        } else if (choice == 4) {
            showExpensesForWeek(expenses);
        } else if (choice == 5) {
            showMonthTotal(expenses);
        } else if (choice == 6) {
            showWeekTotal(expenses);
        } else if (choice == 7) {
            addExpenseType(types);
        } else if (choice == 8) {
            break;
        } else {
            std::cout << "Not built yet\n";
        }
    }

    return 0;
}
