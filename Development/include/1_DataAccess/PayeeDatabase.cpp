#include "include/1_DataAccess/PayeeDatabase.h"

PayeeDatabase::PayeeDatabase(DatabaseManager* database_manager)
{
  database_manager_ = database_manager;
}

void PayeeDatabase::CreateTablePayeesInDatabase()
{
  database_manager_->CreateTableInDatabase("Payees");
}

void PayeeDatabase::ClearTablePayeesInDatabase()
{
  database_manager_->ClearTableInDatabase("Payees");
}

void PayeeDatabase::InsertPayeeToTablePayeesInDatabase(Payee&& model)
{
  bool model_in_database;
  int model_id;
  int model_counter;
  std::tie(model_in_database, model_id, std::ignore, model_counter) = FindPayeeInTablePayeesInDatabase(model.GetName());
  if (model_in_database)
  {
    database_manager_->Execute("UPDATE Payees SET counter = counter + 1 WHERE id = ?", model_id);
    return;
  }
  else
  {
    database_manager_->Execute("INSERT INTO Payees(name, counter) VALUES(?, 1)", model.GetName());
    return;
  }
}

void PayeeDatabase::InsertPayeesToTablePayeesInDatabase(PayeeRepository&& repository)
{
  for (auto i = repository.Begin(); i != repository.End(); ++i)
  {
    InsertPayeeToTablePayeesInDatabase(std::move(*i->first));
  }
}

std::tuple<bool, int, Payee, int> PayeeDatabase::FindPayeeInTablePayeesInDatabase(const std::string& model_name)
{
  auto statement = database_manager_->Query("SELECT * FROM Payees WHERE name = ?", model_name);
  while (database_manager_->Next(statement.get()))
  {
    int model_id = (sqlite3_column_int(statement.get(), 0));
    const unsigned char* model_name_char = (sqlite3_column_text(statement.get(), 1));
    int model_counter = (sqlite3_column_int(statement.get(), 2));
    if (reinterpret_cast<const char*>(model_name_char) == model_name)
    {
      Payee model((reinterpret_cast<const char*>(model_name_char)));
      PLOG_INFO << "Payee with name " << model_name << " is found in table 'Payees' in database";
      return std::make_tuple(true, model_id, model, model_counter);
    }
  }
  PLOG_INFO << "Payee with name " << model_name << " isn't found in table 'Payees' in database";
  return std::make_tuple(false, 0, Payee(), 0);
}

void PayeeDatabase::SetPayeeName(const std::string& model_name, const std::string& name)
{
  bool model_is_in_table = false;
  int model_id;
  Payee model;
  int model_counter;
  std::tie(model_is_in_table, model_id, model, model_counter) = FindPayeeInTablePayeesInDatabase(model_name);
  if (model_is_in_table)
  {
    database_manager_->Execute("UPDATE Payees SET name = ? WHERE id = ?", name, model_id);
  }
}

std::string PayeeDatabase::GetPayeeName(const std::string& model_name)
{
  bool model_is_in_table = false;
  Payee model;
  std::tie(model_is_in_table, std::ignore, model, std::ignore) = FindPayeeInTablePayeesInDatabase(model_name);
  if (model_is_in_table)
  {
    return model.GetName();
  }
  throw std::out_of_range("Record not found: " + model_name);
}

void PayeeDatabase::RemovePayeeFromTablePayeesInDatabase(const std::string& payee_name)
{
  bool payee_is_in_table = false;
  int payee_id;
  std::tie(payee_is_in_table, payee_id, std::ignore, std::ignore) = FindPayeeInTablePayeesInDatabase(payee_name);
  if (payee_is_in_table)
  {
    database_manager_->Execute("DELETE FROM Payees WHERE id = ?", payee_id);
  }
}
