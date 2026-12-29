# Home Accounting

A Windows desktop prototype for household accounting, built with C++17, FLTK and SQLite.

**[Your first three transactions](Documentation/Tutorial.md)** · **[Первые три операции](Documentation/Tutorial.ru.md)**

[Build instructions](BUILDING.md) · [Source code](Development/) · [Tests](Development/test/) · [Database schema](Documentation/Data%20schema.png) · [UI design](Documentation/UI%20Development.pdf)

## Project status

The x64 MSVC build includes the desktop application, GoogleTest tests and automated GUI checks. See [BUILDING.md](BUILDING.md) for dependencies, commands and database locations.

The application is incomplete. Several menu handlers are empty, financial summaries are marked unavailable and transaction lookup by ID is unfinished. Use sample data.

## Screenshots

The forms below use sample data from the [GUI test](Development/test/test_Forms.cpp).

![Main window](Documentation/screenshots/main.png)

| Expense | Income | Transfer |
| --- | --- | --- |
| ![Lunch expense](Documentation/screenshots/expense.png) | ![Workshop income](Documentation/screenshots/income.png) | ![Transfer to savings](Documentation/screenshots/transfer.png) |

## Implemented and tested

- Create the SQLite schema and manage accounts, currencies, categories, tags, payees, descriptions and comments.
- Record an expense with linked records and update the account balance. A regression test forces an insert failure and checks the rollback.
- Submit expenses, income and transfers through FLTK forms. Check both account balances after a transfer and reject invalid amounts and transfers to the same account.
- Start the FLTK main window and exit its event loop.

## Code and design

| Area | Where to start |
| --- | --- |
| Application startup | [main.cpp](Development/main.cpp) creates the finance repository and main window. |
| Domain and storage | [Models](Development/include/0_Models/) represent financial records. [Data access](Development/include/1_DataAccess/) handles persistence. |
| Application logic and interface | [Business logic](Development/include/2_BusinessLogic/) and [GUI](Development/include/3_GUI/) |
| Testing | [GoogleTest sources](Development/test/) include account, currency, category, payee and tag tests. |
| Design documents | [Application architecture](Documentation/Application%20architecture.txt), [database schema](Documentation/Data%20schema.png) and [UI design](Documentation/UI%20Development.pdf) |

## Ideas from the original roadmap

The original plan included budgets, scheduled payments, automatic exchange-rate downloads, nested categories and per-user account visibility. It also covered debts, bank deposits and loans with transaction details, early repayments, shorter terms, reduced instalments or irregular payments. These items describe planned work.

## License

Aliaksei Ivanou's original application code, tests and build scripts are available under the [MIT License](LICENSE), including for commercial use. Keep the copyright and permission notices with copies or substantial portions of the software.

See [license scope and third-party notices](THIRD_PARTY_NOTICES.md) for the covered paths, external libraries, submodules and exclusions. Third-party components retain their own terms.
