#include "include/1_DataAccess/CurrencyDatabase.h"

CurrencyDatabase::CurrencyDatabase(DatabaseManager* database_manager)
{
  database_manager_ = database_manager;
}

void CurrencyDatabase::CreateTableCurrenciesInDatabase()
{
  database_manager_->CreateTableInDatabase("Currencies");
}

void CurrencyDatabase::ClearTableCurrenciesInDatabase()
{
  database_manager_->ClearTableInDatabase("Currencies");
}

void CurrencyDatabase::InsertCurrencyToTableCurrenciesInDatabase(Currency&& model)
{
  bool model_in_database;
  std::tie(model_in_database, std::ignore, std::ignore) = FindCurrencyInTableCurrenciesInDatabase(model.GetName());
  if (model_in_database)
  {
    PLOG_ERROR << "Table 'Currencies' has this currency";
    return;
  }
  else
  {
    database_manager_->Execute("INSERT INTO Currencies(name, code, activity) VALUES(?, ?, ?)",
                               model.GetName(), model.GetCode(), model.GetActivity());
    return;
  }
}

void CurrencyDatabase::InsertCurrenciesToTableCurrenciesInDatabase(CurrencyRepository&& repository)
{
  for (auto i = repository.Begin(); i != repository.End(); ++i)
  {
    InsertCurrencyToTableCurrenciesInDatabase(std::move(**i));
  }
}

std::tuple<bool, int, Currency> CurrencyDatabase::FindCurrencyInTableCurrenciesInDatabase(const std::string& model_name)
{
  auto statement = database_manager_->Query("SELECT * FROM Currencies WHERE name = ?", model_name);
  while (database_manager_->Next(statement.get()))
  {
    int model_id = (sqlite3_column_int(statement.get(), 0));
    const unsigned char* model_name_char = (sqlite3_column_text(statement.get(), 1));
    const unsigned char* model_code_char = (sqlite3_column_text(statement.get(), 2));
    int model_activity = (sqlite3_column_int(statement.get(), 3));
    if (reinterpret_cast<const char*>(model_name_char) == model_name)
    {
      Currency model((reinterpret_cast<const char*>(model_name_char)), (reinterpret_cast<const char*>(model_code_char)), model_activity);
      PLOG_INFO << "Currency with name " << model_name << " is found in table 'Currencies' in database";
      return std::make_tuple(true, model_id, model);
    }
  }
  PLOG_INFO << "Currency with name " << model_name << " isn't found in table 'Currencies' in database";
  return std::make_tuple(false, 0, Currency());
}

std::tuple<bool, int, Currency> CurrencyDatabase::FindCurrencyByCodeInTableCurrenciesInDatabase(const std::string& model_code)
{
  auto statement = database_manager_->Query("SELECT * FROM Currencies WHERE code = ?", model_code);
  while (database_manager_->Next(statement.get()))
  {
    int model_id = (sqlite3_column_int(statement.get(), 0));
    const unsigned char* model_name_char = (sqlite3_column_text(statement.get(), 1));
    const unsigned char* model_code_char = (sqlite3_column_text(statement.get(), 2));
    int model_activity = (sqlite3_column_int(statement.get(), 3));
    if (reinterpret_cast<const char*>(model_code_char) == model_code)
    {
      Currency model((reinterpret_cast<const char*>(model_name_char)), (reinterpret_cast<const char*>(model_code_char)), model_activity);
      PLOG_INFO << "Currency with code " << model_code << " is found in table 'Currencies' in database";
      return std::make_tuple(true, model_id, model);
    }
  }
  PLOG_INFO << "Currency with code " << model_code << " isn't found in table 'Currencies' in database";
  return std::make_tuple(false, 0, Currency());
}

void CurrencyDatabase::SetCurrencyName(const std::string& model_name, const std::string& name)
{
  bool model_is_in_table = false;
  int model_id;
  Currency model;
  std::tie(model_is_in_table, model_id, model) = FindCurrencyInTableCurrenciesInDatabase(model_name);
  if (model_is_in_table)
  {
    database_manager_->Execute("UPDATE Currencies SET name = ? WHERE id = ?", name, model_id);
  }
}

void CurrencyDatabase::SetCurrencyCode(const std::string& model_name, const std::string& code)
{
  bool model_is_in_table = false;
  int model_id;
  Currency model;
  std::tie(model_is_in_table, model_id, model) = FindCurrencyInTableCurrenciesInDatabase(model_name);
  if (model_is_in_table)
  {
    database_manager_->Execute("UPDATE Currencies SET code = ? WHERE id = ?", code, model_id);
  }
}

void CurrencyDatabase::SetCurrencyActivity(const std::string& model_name, const bool activity)
{
  bool model_is_in_table = false;
  int model_id;
  Currency model;
  std::tie(model_is_in_table, model_id, model) = FindCurrencyInTableCurrenciesInDatabase(model_name);
  if (model_is_in_table)
  {
    database_manager_->Execute("UPDATE Currencies SET activity = ? WHERE id = ?", activity, model_id);
  }
}

std::string CurrencyDatabase::GetCurrencyName(const std::string& model_name)
{
  bool model_is_in_table = false;
  Currency model;
  std::tie(model_is_in_table, std::ignore, model) = FindCurrencyInTableCurrenciesInDatabase(model_name);
  if (model_is_in_table)
  {
    return model.GetName();
  }
  throw std::out_of_range("Record not found: " + model_name);
}

std::string CurrencyDatabase::GetCurrencyCode(const std::string& model_name)
{
  bool model_is_in_table = false;
  Currency model;
  std::tie(model_is_in_table, std::ignore, model) = FindCurrencyInTableCurrenciesInDatabase(model_name);
  if (model_is_in_table)
  {
    return model.GetCode();
  }
  throw std::out_of_range("Record not found: " + model_name);
}

bool CurrencyDatabase::GetCurrencyActivity(const std::string& model_name)
{
  bool model_is_in_table = false;
  Currency model;
  std::tie(model_is_in_table, std::ignore, model) = FindCurrencyInTableCurrenciesInDatabase(model_name);
  if (model_is_in_table)
  {
    return model.GetActivity();
  }
  throw std::out_of_range("Record not found: " + model_name);
}

void CurrencyDatabase::SwitchCurrencyActivity(const std::string& model_name)
{
  bool model_activity = GetCurrencyActivity(model_name);
  SetCurrencyActivity(model_name, !model_activity);
}

void CurrencyDatabase::SwitchOnCurrencyActivity(const std::string& model_name)
{
  SetCurrencyActivity(model_name, true);
}

void CurrencyDatabase::SwitchOffCurrencyActivity(const std::string& model_name)
{
  SetCurrencyActivity(model_name, false);
}

void CurrencyDatabase::RemoveCurrencyFromTableCurrenciesInDatabase(const std::string& currency_name)
{
  bool currency_is_in_table = false;
  int currency_id;
  std::tie(currency_is_in_table, currency_id, std::ignore) = FindCurrencyInTableCurrenciesInDatabase(currency_name);
  if (currency_is_in_table)
  {
    database_manager_->Execute("DELETE FROM Currencies WHERE id = ?", currency_id);
  }
}
