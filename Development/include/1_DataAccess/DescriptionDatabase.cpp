#include "include/1_DataAccess/DescriptionDatabase.h"

DescriptionDatabase::DescriptionDatabase(DatabaseManager* database_manager)
{
  database_manager_ = database_manager;
}

void DescriptionDatabase::CreateTableDescriptionsInDatabase()
{
  database_manager_->CreateTableInDatabase("Descriptions");
}

void DescriptionDatabase::ClearTableDescriptionsInDatabase()
{
  database_manager_->ClearTableInDatabase("Descriptions");
}

void DescriptionDatabase::InsertDescriptionToTableDescriptionsInDatabase(Description&& model)
{
  bool model_in_database;
  int model_id;
  int model_counter;
  std::tie(model_in_database, model_id, std::ignore, model_counter) = FindDescriptionInTableDescriptionsInDatabase(model.GetName());
  if (model_in_database)
  {
    database_manager_->Execute("UPDATE Descriptions SET counter = counter + 1 WHERE id = ?", model_id);
    return;
  }
  else
  {
    database_manager_->Execute("INSERT INTO Descriptions(name, counter) VALUES(?, 1)", model.GetName());
    return;
  }
}

void DescriptionDatabase::InsertDescriptionsToTableDescriptionsInDatabase(DescriptionRepository&& repository)
{
  for (auto i = repository.Begin(); i != repository.End(); ++i)
  {
    InsertDescriptionToTableDescriptionsInDatabase(std::move(*i->first));
  }
}

std::tuple<bool, int, Description, int> DescriptionDatabase::FindDescriptionInTableDescriptionsInDatabase(const std::string& model_name)
{
  auto statement = database_manager_->Query("SELECT * FROM Descriptions WHERE name = ?", model_name);
  while (database_manager_->Next(statement.get()))
  {
    int model_id = (sqlite3_column_int(statement.get(), 0));
    const unsigned char* model_name_char = (sqlite3_column_text(statement.get(), 1));
    int model_counter = (sqlite3_column_int(statement.get(), 2));
    if (reinterpret_cast<const char*>(model_name_char) == model_name)
    {
      Description model((reinterpret_cast<const char*>(model_name_char)));
      PLOG_INFO << "Description with name " << model_name << " is found in table 'Descriptions' in database";
      return std::make_tuple(true, model_id, model, model_counter);
    }
  }
  PLOG_INFO << "Description with name " << model_name << " isn't found in table 'Descriptions' in database";
  return std::make_tuple(false, 0, Description(), 0);
}

void DescriptionDatabase::SetDescriptionName(const std::string& model_name, const std::string& name)
{
  bool model_is_in_table = false;
  int model_id;
  Description model;
  int model_counter;
  std::tie(model_is_in_table, model_id, model, model_counter) = FindDescriptionInTableDescriptionsInDatabase(model_name);
  std::string model_old_name = model.GetName();
  if (model_is_in_table)
  {
    database_manager_->Execute("UPDATE Descriptions SET name = ? WHERE id = ?", name, model_id);
  }
}

std::string DescriptionDatabase::GetDescriptionName(const std::string& model_name)
{
  bool model_is_in_table = false;
  Description model;
  std::tie(model_is_in_table, std::ignore, model, std::ignore) = FindDescriptionInTableDescriptionsInDatabase(model_name);
  if (model_is_in_table)
  {
    return model.GetName();
  }
  throw std::out_of_range("Record not found: " + model_name);
}

void DescriptionDatabase::RemoveDescriptionFromTableDescriptionsInDatabase(const std::string& description_name)
{
  bool description_is_in_table = false;
  int description_id;
  std::tie(description_is_in_table, description_id, std::ignore, std::ignore) = FindDescriptionInTableDescriptionsInDatabase(description_name);
  if (description_is_in_table)
  {
    database_manager_->Execute("DELETE FROM Descriptions WHERE id = ?", description_id);
  }
}
