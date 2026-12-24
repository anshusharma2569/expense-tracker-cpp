# Expense Tracker (C++)

A console-based expense tracker written in C++ to manage all my expenses.

## What it does
- Add an expense with: type (food, rent, groceries, etc.), amount, description and date
- Dates are entered and shown in DD/MM/YYYY format
- The day of the week (Sunday to Saturday) is shown automatically for each date
- Add new expense types to my own list
- Show all expenses, including what I spent on each day
- Filter expenses by month
- Filter expenses by week (a week runs Sunday to Saturday)
- Show the total spent in a month and in a week
- Save everything in expenses.csv, so the data is still there after I close the program

## What it does NOT do (for now)
1. No login or multiple users
2. No graphical window or web page
3. No chat
4. No internet

## Sample screen
```
===== Expense Tracker =====
1. Add expense
2. Show all expenses
3. Show expenses for a month
4. Show expenses for a week
5. Show month total
6. Show week total
7. Add new expense type
8. Exit
Choose:
```

## Sample expense line
```
15/12/2026 | Tuesday | Food | 250.00 | Lunch at canteen
```
## Screenshot
![Listof expenses](<Expense tracker list.png>) 

![Expense tracker menu](<Expense tracker menu.png>)

## How to build and run (Windows)
Requires a C++ compiler such as MinGW g++.

1. Clone the repo: `git clone https://github.com/anshusharma2569/expense-tracker-cpp.git`
2. Go into the folder: `cd expense-tracker-cpp`
3. Compile: `g++ -std=c++14 -Wall -Wextra main.cpp -o expense-tracker.exe`
4. Run: `.\expense-tracker.exe`

## Files
- main.cpp: the whole program
- expenses.csv: saved expenses (created automatically)
- types.txt: saved expense types (created automatically)
- SPEC.md: the plan I wrote before coding
- AGENTS.md: the rules I gave the AI coding agent

## What I learned
- Planning first (README and SPEC) made the AI agent's code much easier to check, because I knew exactly what I wanted.
- I built the program one small feature at a time and committed after each, so I could always undo a mistake.
- I tested bad input on purpose and found a bug: a comma in a type name would break the CSV file. I fixed it myself.
- I learned to read and run the agent's code before accepting it, and to handle wrong input like letters instead of numbers.

## Future ideas
- Delete or edit an expense
- Search expenses by type
- Show totals by type