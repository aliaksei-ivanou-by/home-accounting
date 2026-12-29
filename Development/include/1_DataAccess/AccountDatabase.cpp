#include "include/1_DataAccess/AccountDatabase.h"

AccountDatabase::AccountDatabase(DatabaseManager* database_manager, CurrencyDatabase* currency_database)
{
  database_manager_ = database_manager;
  currency_database_ = currency_database;
}

void AccountDatabase::CreateTableAccountsInDatabase()
{
  database_manager_->CreateTableInDatabase("Accounts");
}

void AccountDatabase::ClearTableAccountsInDatabase()
{
  database_manager_->ClearTableInDatabase("Accounts");
}

void AccountDatabase::InsertAccountToTableAccountsInDatabase(Account&& model)
{
  bool model_currency_in_database = false;
  int model_currency_id;
  std::tie(model_currency_in_database, model_currency_id, std::ignore) = currency_database_->FindCurrencyInTableCurrenciesInDatabase(model.GetCurrency().GetName());
  if (!model_currency_in_database)
  {
    currency_database_->InsertCurrencyToTableCurrenciesInDatabase(model.GetCurrency());
    std::tie(model_currency_in_database, model_currency_id, std::ignore) = currency_database_->FindCurrencyInTableCurrenciesInDatabase(model.GetCurrency().GetName());
  }

  bool model_in_database;
  int model_id;
  std::tie(model_in_database, model_id, std::ignore) = FindAccountInTableAccountsInDatabase(model.GetName());
  if (model_in_database)
  {
    PLOG_ERROR << "Table 'Account' has this account";
    return;
  }
  else
  {
    database_manager_->Execute("INSERT INTO Accounts(name, amount, currency) VALUES(?, ?, ?)",
                               model.GetName(), model.GetAmount(), model_currency_id);
    return;
  }
}

void AccountDatabase::InsertAccountsToTableAccountsInDatabase(AccountRepository&& repository)
{
  for (auto i = repository.Begin(); i != repository.End(); ++i)
  {
    InsertAccountToTableAccountsInDatabase(std::move(**i));
  }
}

std::tuple<bool, int, Account> AccountDatabase::FindAccountInTableAccountsInDatabase(const std::string& model_name)
{
  auto statement = database_manager_->Query("SELECT * FROM Accounts WHERE name = ?", model_name);
  while (database_manager_->Next(statement.get()))
  {
    int model_id = (sqlite3_column_int(statement.get(), 0));
    const unsigned char* model_name_char = (sqlite3_column_text(statement.get(), 1));
    double model_amount = (sqlite3_column_double(statement.get(), 2));
    int model_currency = (sqlite3_column_int(statement.get(), 3));
    if (reinterpret_cast<const char*>(model_name_char) == model_name)
    {
      auto currency_row = database_manager_->Query("SELECT * FROM Currencies WHERE id = ?", model_currency);
      if (!database_manager_->Next(currency_row.get()))
      {
        throw std::runtime_error("Account references a missing currency");
      }
      Currency currency(reinterpret_cast<const char*>(sqlite3_column_text(currency_row.get(), 1)),
                        reinterpret_cast<const char*>(sqlite3_column_text(currency_row.get(), 2)),
                        sqlite3_column_int(currency_row.get(), 3) != 0);
      Account model((reinterpret_cast<const char*>(model_name_char)), model_amount, currency);
      PLOG_INFO << "Account with name '" << model_name << "' is found in table 'Accounts' in database";
      return std::make_tuple(true, model_id, model);
    }
  }
  PLOG_INFO << "Account with name '" << model_name << "' isn't found in table 'Accounts' in database";
  return std::make_tuple(false, 0, Account());
}

void AccountDatabase::SetAccountName(const std::string& model_name, const std::string& name)
{
  bool model_is_in_table = false;
  int model_id;
  Account model;
  std::tie(model_is_in_table, model_id, model) = FindAccountInTableAccountsInDatabase(model_name);
  if (model_is_in_table)
  {
    database_manager_->Execute("UPDATE Accounts SET name = ? WHERE id = ?", name, model_id);
  }
}

void AccountDatabase::SetAccountAmount(const std::string& model_name, const NUM amount)
{
  bool model_is_in_table = false;
  int model_id;
  Account model;
  std::tie(model_is_in_table, model_id, model) = FindAccountInTableAccountsInDatabase(model_name);
  if (model_is_in_table)
  {
    database_manager_->Execute("UPDATE Accounts SET amount = ? WHERE id = ?", amount, model_id);
  }
}

void AccountDatabase::SetAccountCurrency(const std::string& model_name, Currency&& currency)
{
  bool currency_is_in_table = false;
  int currency_id;
  Currency currency_in_table;
  std::tie(currency_is_in_table, currency_id, currency_in_table) = currency_database_->FindCurrencyInTableCurrenciesInDatabase(currency.GetName());
  if (!currency_is_in_table)
  {
    currency_database_->InsertCurrencyToTableCurrenciesInDatabase(std::move(currency));
    std::tie(currency_is_in_table, currency_id, currency_in_table) = currency_database_->FindCurrencyInTableCurrenciesInDatabase(currency.GetName());
  }
  bool model_is_in_table = false;
  int model_id;
  Account model;
  std::tie(model_is_in_table, model_id, model) = FindAccountInTableAccountsInDatabase(model_name);
  if (model_is_in_table)
  {
    database_manager_->Execute("UPDATE Accounts SET currency = ? WHERE id = ?", currency_id, model_id);
  }
}

std::string AccountDatabase::GetAccountName(const std::string& model_name)
{
  bool model_is_in_table = false;
  Account model;
  std::tie(model_is_in_table, std::ignore, model) = FindAccountInTableAccountsInDatabase(model_name);
  if (model_is_in_table)
  {
    return model.GetName();
  }
  throw std::out_of_range("Record not found: " + model_name);
}

NUM AccountDatabase::GetAccountAmount(const std::string& model_name)
{
  bool model_is_in_table = false;
  Account model;
  std::tie(model_is_in_table, std::ignore, model) = FindAccountInTableAccountsInDatabase(model_name);
  if (model_is_in_table)
  {
    return model.GetAmount();
  }
  throw std::out_of_range("Record not found: " + model_name);
}

Currency AccountDatabase::GetAccountCurrency(const std::string& model_name)
{
  bool model_is_in_table = false;
  Account model;
  std::tie(model_is_in_table, std::ignore, model) = FindAccountInTableAccountsInDatabase(model_name);
  if (model_is_in_table)
  {
    return model.GetCurrency();
  }
  throw std::out_of_range("Record not found: " + model_name);
}

void AccountDatabase::RemoveAccountFromTableAccountsInDatabase(const std::string& account_name)
{
  bool account_is_in_table = false;
  int account_id;
  Account model;
  std::tie(account_is_in_table, account_id, std::ignore) = FindAccountInTableAccountsInDatabase(account_name);
  if (account_is_in_table)
  {
    database_manager_->Execute("DELETE FROM Accounts WHERE id = ?", account_id);
  }
}
