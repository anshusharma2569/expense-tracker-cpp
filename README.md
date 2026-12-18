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