#include "include/3_GUI/Window_Main.h"

Window_Main::Window_Main(
  Point xy,
  int w,
  int h,
  const std::string& title,
  std::shared_ptr<FinanceRepository> ptrFinanceRepositoryForAdd):
  Window{ xy, w, h, title },
  menuAddTransaction{ Point(14, 14), 180, 36, Menu::horizontal, "Transactions" },
  menuMain{ Point(14, 66), 310, 30, Menu::vertical, "Navigation" },
  menuStatistics{ Point(344, 66), 220, 36, Menu::vertical, "Statistics" },
  menuStatisticsText{ Point(564, 66), 178, 36, Menu::vertical, "Values" },
  menuFooter{ Point(14, h - 48), (w - 28) / 7, 34, Menu::horizontal, "Tools" },
  button_pushed(false),
  buttonQuit(Point(x_max() - 90, 14), 76, 36, "Quit", cbQuit),
  ptrFinanceRepository{ ptrFinanceRepositoryForAdd }
{
  attach(buttonQuit);
  menuAddTransaction.attach(new Button(Point(0, 0), 0, 0, "+ Expense", cbMenuMainAddTransactionExpense));
  menuAddTransaction.attach(new Button(Point(0, 0), 0, 0, "+ Income", cbMenuMainAddTransactionIncome));
  menuAddTransaction.attach(new Button(Point(0, 0), 0, 0, "+ Transfer", cbMenuMainAddTransactionTransfer));
  attach(menuAddTransaction);

  menuMain.attach(new Button(Point(0, 0), 0, 0, "Transactions", cbMenuMainTransactions));
  menuMain.attach(new Button(Point(0, 0), 0, 0, "Accounts", cbMenuMainAccounts));
  menuMain.attach(new Button(Point(0, 0), 0, 0, "Planned", cbMenuMainPlanned));
  menuMain.attach(new Button(Point(0, 0), 0, 0, "Reports", cbMenuMainReports));
  menuMain.attach(new Button(Point(0, 0), 0, 0, "Budget", cbMenuMainBudget));
  menuMain.attach(new Button(Point(0, 0), 0, 0, "Statistics", cbMenuMainStatistics));
  attach(menuMain);

  menuStatistics.attach(new Button(Point(0, 0), 0, 0, "Net Worth", cbMenuStatisticsNetWorth));
  menuStatistics.attach(new Button(Point(0, 0), 0, 0, "Liabilities", cbMenuStatisticsLiabilities));
  menuStatistics.attach(new Button(Point(0, 0), 0, 0, "Expenses Today", cbMenuStatisticsExpensesToday));
  menuStatistics.attach(new Button(Point(0, 0), 0, 0, "Expenses This Month", cbMenuStatisticsExpensesThisMonth));
  menuStatistics.attach(new Button(Point(0, 0), 0, 0, "Income This Month", cbMenuStatisticsIncomeThisMonth));
  attach(menuStatistics);

  menuStatisticsText.attach(new Button(Point(0, 0), 0, 0, "Unavailable", cbMenuStatisticsTextNetWorth));
  menuStatisticsText.attach(new Button(Point(0, 0), 0, 0, "Unavailable", cbMenuStatisticsTextLiabilities));
  menuStatisticsText.attach(new Button(Point(0, 0), 0, 0, "Unavailable", cbMenuStatisticsTextExpensesToday));
  menuStatisticsText.attach(new Button(Point(0, 0), 0, 0, "Unavailable", cbMenuStatisticsTextExpensesThisMonth));
  menuStatisticsText.attach(new Button(Point(0, 0), 0, 0, "Unavailable", cbMenuStatisticsTextIncomeThisMonth));
  attach(menuStatisticsText);

  menuFooter.attach(new Button(Point(0, 0), 0, 0, "Add Account", cbMenuFooterAddAccount));
  menuFooter.attach(new Button(Point(0, 0), 0, 0, "New Group", cbMenuFooterAddAccountGroup));
  menuFooter.attach(new Button(Point(0, 0), 0, 0, "Add Budget", cbMenuFooterAddBudget));
  menuFooter.attach(new Button(Point(0, 0), 0, 0, "Import", cbMenuFooterImport));
  menuFooter.attach(new Button(Point(0, 0), 0, 0, "Export", cbMenuFooterExport));
  menuFooter.attach(new Button(Point(0, 0), 0, 0, "Settings", cbMenuFooterSettings));
  menuFooter.attach(new Button(Point(0, 0), 0, 0, "Help", cbMenuFooterHelp));
  attach(menuFooter);

}

void Window_Main::menuMainAddTransactionExpense()
{
  Window_AddTransactionExpense addTransactionExpense("Add Expense", ptrFinanceRepository);
  addTransactionExpense.wait_for_button();
}

void Window_Main::menuMainAddTransactionIncome()
{
  Window_AddTransactionIncome addTransactionIncome("Add Income", ptrFinanceRepository);
  addTransactionIncome.wait_for_button();
}

void Window_Main::menuMainAddTransactionTransfer()
{
  Window_AddTransactionTransfer addTransactionTransfer("Add Transfer", ptrFinanceRepository);
  addTransactionTransfer.wait_for_button();
}

void Window_Main::menuMainTransactions()
{}

void Window_Main::menuMainAccounts()
{}

void Window_Main::menuMainPlanned()
{}

void Window_Main::menuMainReports()
{}

void Window_Main::menuMainBudget()
{}

void Window_Main::menuMainStatistics()
{}

void Window_Main::menuStatisticsNetWorth()
{}

void Window_Main::menuStatisticsLiabilities()
{}

void Window_Main::menuStatisticsExpensesToday()
{}

void Window_Main::menuStatisticsExpensesThisMonth()
{}

void Window_Main::menuStatisticsIncomeThisMonth()
{}

void Window_Main::menuStatisticsTextNetWorth()
{}

void Window_Main::menuStatisticsTextLiabilities()
{}

void Window_Main::menuStatisticsTextExpensesToday()
{}

void Window_Main::menuStatisticsTextExpensesThisMonth()
{}

void Window_Main::menuStatisticsTextIncomeThisMonth()
{}

void Window_Main::menuFooterAddAccount()
{}

void Window_Main::menuFooterAddAccountGroup()
{}

void Window_Main::menuFooterAddBudget()
{}

void Window_Main::menuFooterImport()
{}

void Window_Main::menuFooterExport()
{}

void Window_Main::menuFooterSettings()
{}

void Window_Main::menuFooterHelp()
{}

void Window_Main::cbMenuMainAddTransactionExpense(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuMainAddTransactionExpense();
}

void Window_Main::cbMenuMainAddTransactionIncome(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuMainAddTransactionIncome();
}

void Window_Main::cbMenuMainAddTransactionTransfer(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuMainAddTransactionTransfer();
}

void Window_Main::cbMenuMainTransactions(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuMainTransactions();
}

void Window_Main::cbMenuMainAccounts(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuMainAccounts();
}

void Window_Main::cbMenuMainPlanned(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuMainPlanned();
}

void Window_Main::cbMenuMainReports(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuMainReports();
}

void Window_Main::cbMenuMainBudget(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuMainBudget();
}

void Window_Main::cbMenuMainStatistics(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuMainStatistics();
}

void Window_Main::cbMenuStatisticsNetWorth(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuStatisticsNetWorth();
}

void Window_Main::cbMenuStatisticsLiabilities(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuStatisticsLiabilities();
}

void Window_Main::cbMenuStatisticsExpensesToday(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuStatisticsExpensesToday();
}

void Window_Main::cbMenuStatisticsExpensesThisMonth(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuStatisticsExpensesThisMonth();
}

void Window_Main::cbMenuStatisticsIncomeThisMonth(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuStatisticsIncomeThisMonth();
}

void Window_Main::cbMenuStatisticsTextNetWorth(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuStatisticsTextNetWorth();
}

void Window_Main::cbMenuStatisticsTextLiabilities(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuStatisticsTextLiabilities();
}

void Window_Main::cbMenuStatisticsTextExpensesToday(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuStatisticsTextExpensesToday();
}

void Window_Main::cbMenuStatisticsTextExpensesThisMonth(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuStatisticsTextExpensesThisMonth();
}

void Window_Main::cbMenuStatisticsTextIncomeThisMonth(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuStatisticsTextIncomeThisMonth();
}

void Window_Main::cbMenuFooterAddAccount(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuFooterAddAccount();
}

void Window_Main::cbMenuFooterAddAccountGroup(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuFooterAddAccountGroup();
}

void Window_Main::cbMenuFooterAddBudget(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuFooterAddBudget();
}

void Window_Main::cbMenuFooterImport(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuFooterImport();
}

void Window_Main::cbMenuFooterExport(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuFooterExport();
}

void Window_Main::cbMenuFooterSettings(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuFooterSettings();
}

void Window_Main::cbMenuFooterHelp(Address, Address pw)
{
  reference_to<Window_Main>(pw).menuFooterHelp();
}

bool Window_Main::wait_for_button()
{
  show();
  button_pushed = false;
#if 1
  while (!button_pushed) Fl::wait();
  Fl::redraw();
#else
  Fl::run();
#endif
  return button_pushed;
}

void Window_Main::cbQuit(Address, Address pw)
{
  reference_to<Window_Main>(pw).quit();
}

void Window_Main::quit()
{
  button_pushed = true;
  hide();
}
