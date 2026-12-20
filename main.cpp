#include <iostream>
#include <limits>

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

// Runs the main menu loop until the user chooses to exit.
int main() {
    int choice = 0;

    while (true) {
        printMenu();

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Not built yet\n";
            continue;
        }

        if (choice == 8) {
            break;
        }

        std::cout << "Not built yet\n";
    }

    return 0;
}
