# Your first three transactions

[Русская версия](Tutorial.ru.md) · [Home](../README.md)

Record a workshop payment, pay for lunch and move some money into savings. Use sample data while the application is a prototype.

## Start with an empty database

[Build the Release configuration](../BUILDING.md). Run this in PowerShell from the repository root. It prints a new temporary folder and launches the app there. Keep the path to find your sample `database.db` later. Each run creates a fresh folder.

```powershell
$app = (Resolve-Path .\build\Release\main.exe).Path
$demo = New-Item -ItemType Directory -Path (Join-Path $env:TEMP ([guid]::NewGuid().ToString()))
$demo.FullName
Start-Process -FilePath $app -WorkingDirectory $demo.FullName -Wait
```

![Main window with three transaction buttons at the top](screenshots/main.png)

Use the three buttons at the top left. The first transaction creates the account automatically. Use the same spelling each time. **OK** saves the entry. **Cancel** or closing the form discards it. If the form stays open after **OK**, check its title for an error. Enter positive amounts with a decimal point.

## 1. Receive 75.00

Choose **+ Income**. Enter `Checking` in **Account** and `75.00` in **Amount**. Fill in the remaining fields as shown and press **OK**. **Payee** identifies the other party, **Category** groups similar entries and **Tag** adds a label.

![Income from a workshop paid by Studio](screenshots/income.png)

## 2. Spend 12.50 on lunch

Choose **+ Expense**. Use `Checking` again. Enter `12.50` without a minus sign. Copy the remaining fields and press **OK**. The expense reduces the balance to **62.50**.

![Lunch at Corner Cafe in the Food category](screenshots/expense.png)

## 3. Move 40.00 to savings

Choose **+ Transfer**. Set **Account From** to `Checking` and **Account To** to `Savings`. Enter `40.00`, complete the form and press **OK**. This creates the second account. A transfer changes where the money is held and leaves the combined balance unchanged.

![Transfer from Checking to Savings](screenshots/transfer.png)

## Check the result

| After | Checking | Savings | Total |
| --- | ---: | ---: | ---: |
| Workshop | 75.00 | — | 75.00 |
| Lunch | 62.50 | — | 62.50 |
| Transfer | 22.50 | 40.00 | 62.50 |

The dashboard still shows **Unavailable**. Choose **Quit**, open the sample `database.db` in a SQLite viewer and run this read-only query to check the final row.

```sql
SELECT name, printf('%.2f', amount) AS balance
FROM Accounts
WHERE name IN ('Checking', 'Savings')
ORDER BY name;
```

To verify the same steps on a separate in-memory database, run `ctest --test-dir build -C Release -R first_transactions --output-on-failure` from the repository root.
