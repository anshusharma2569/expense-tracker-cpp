## Part 1: One expense has
- date: text, DD/MM/YYYY
- type: text (Food, Rent, Groceries...)
- amount: decimal number
- description: text

## Part 2: How it is saved in expenses.csv
One expense per line, with commas between the fields:
15/12/2026,Food,250.00,Lunch at canteen
The weekday is NOT saved. The program works it out from the date
## Part 3: Jobs the program must do 
1. Load expenses: read expenses.csv when the program starts.If the file doesnot exists, start with  new file .
2. Save Expenses : write all the expenses to expenses.csv .
3. Add a new Expense: ask the user for date, type, amount, description and save it.
4. Display Expenses in months.csv or week.csv
5. first add expenses with description where heor she spend it with .
6. then show total expenses with filter by week or filter by month.
 ## Part 4: Rules (what counts as wrong input)
- Amount must be more than 0
- Date must be a real date (no 31/02/2026) and must use the DD/MM/YYYY format
- Type can't be empty
- A comma in the description would break the CSV file, so replace each comma with a space when saving.
Type names cannot contain commas.