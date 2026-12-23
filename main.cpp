#include <fstream>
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

// Asks the user for expense details and adds a valid expense to the list.
void addExpense(std::vector<Expense>& expenses) {
    Expense item;

    std::cout << "Date (DD/MM/YYYY): ";
    std::getline(std::cin, item.date);

    while (true) {
        std::cout << "Type: ";
        std::getline(std::cin, item.type);
        if (!item.type.empty()) {
            break;
        }
        std::cout << "Type cannot be empty. Please try again.\n";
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
        std::cout << expenses[i].date << " | "
                  << expenses[i].type << " | "
                  << expenses[i].amount << " | "
                  << expenses[i].description << '\n';
    }
}

// Runs the main menu loop until the user chooses to exit.
int main() {
    std::vector<Expense> expenses;
    loadExpenses(expenses);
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
            addExpense(expenses);
            saveExpenses(expenses);
        } else if (choice == 2) {
            showAllExpenses(expenses);
        } else if (choice == 8) {
            break;
        } else {
            std::cout << "Not built yet\n";
        }
    }

    return 0;
}
