# Home Accounting

A Windows desktop application for tracking household finances across multiple currencies. Each account keeps its own currency. A shared base currency makes balances and transactions comparable across accounts.

[Build instructions](BUILDING.md) · [Source code](Development/) · [Tests](Development/test/) · [Database schema](Documentation/Data%20schema.png) · [UI design](Documentation/UI%20Development.pdf)

## Project status

This is a historical C++ project built around FLTK and SQLite. The original CMake configuration targets MSVC. A build with current tools has yet to be verified. See the [build notes](BUILDING.md) for the known configuration issues and dependencies.

## Core features

- Record income and expenses with an account, amount, category, tags, date, time, location, discount, quantity and notes.
- View account balances and transaction amounts in the base currency.
- Transfer money between accounts and adjust the proposed exchange rate.
- Compare average transaction amounts and review income and expenses by day, weekday, weekend or month.
- Organize transactions with single-level categories and tags.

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

See [license scope and third-party notices](THIRD_PARTY_NOTICES.md) for the covered paths, bundled libraries, submodules and exclusions. Third-party components retain their own terms.
