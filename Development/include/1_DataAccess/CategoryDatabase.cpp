#include "include/1_DataAccess/CategoryDatabase.h"

CategoryDatabase::CategoryDatabase(DatabaseManager* database_manager)
{
  database_manager_ = database_manager;
}

void CategoryDatabase::CreateTableCategoriesInDatabase()
{
  database_manager_->CreateTableInDatabase("Categories");
}

void CategoryDatabase::ClearTableCategoriesInDatabase()
{
  database_manager_->ClearTableInDatabase("Categories");
}

void CategoryDatabase::InsertCategoryToTableCategoriesInDatabase(Category&& model)
{
  bool model_in_database;
  int model_id;
  int model_counter;
  std::tie(model_in_database, model_id, std::ignore, model_counter) = FindCategoryInTableCategoriesInDatabase(model.GetName());
  if (model_in_database)
  {
    database_manager_->Execute("UPDATE Categories SET counter = counter + 1 WHERE id = ?", model_id);
    return;
  }
  else
  {
    database_manager_->Execute("INSERT INTO Categories(name, counter) VALUES(?, 1)", model.GetName());
    return;
  }
}

void CategoryDatabase::InsertCategoriesToTableCategoriesInDatabase(CategoryRepository&& repository)
{
  for (auto i = repository.Begin(); i != repository.End(); ++i)
  {
    InsertCategoryToTableCategoriesInDatabase(std::move(*i->first));
  }
}

std::tuple<bool, int, Category, int> CategoryDatabase::FindCategoryInTableCategoriesInDatabase(const std::string& model_name)
{
  auto statement = database_manager_->Query("SELECT * FROM Categories WHERE name = ?", model_name);
  while (database_manager_->Next(statement.get()))
  {
    int model_id = (sqlite3_column_int(statement.get(), 0));
    const unsigned char* model_name_char = (sqlite3_column_text(statement.get(), 1));
    int model_counter = (sqlite3_column_int(statement.get(), 2));
    if (reinterpret_cast<const char*>(model_name_char) == model_name)
    {
      Category model((reinterpret_cast<const char*>(model_name_char)));
      PLOG_INFO << "Category with name " << model_name << " is found in table 'Categories' in database";
      return std::make_tuple(true, model_id, model, model_counter);
    }
  }
  PLOG_INFO << "Category with name " << model_name << " isn't found in table 'Categories' in database";
  return std::make_tuple(false, 0, Category(), 0);
}

void CategoryDatabase::SetCategoryName(const std::string& model_name, const std::string& name)
{
  bool model_is_in_table = false;
  int model_id;
  Category model;
  int model_counter;
  std::tie(model_is_in_table, model_id, model, model_counter) = FindCategoryInTableCategoriesInDatabase(model_name);
  if (model_is_in_table)
  {
    database_manager_->Execute("UPDATE Categories SET name = ? WHERE id = ?", name, model_id);
  }
}

std::string CategoryDatabase::GetCategoryName(const std::string& model_name)
{
  bool model_is_in_table = false;
  Category model;
  std::tie(model_is_in_table, std::ignore, model, std::ignore) = FindCategoryInTableCategoriesInDatabase(model_name);
  if (model_is_in_table)
  {
    return model.GetName();
  }
  throw std::out_of_range("Record not found: " + model_name);
}

void CategoryDatabase::RemoveCategoryFromTableCategoriesInDatabase(const std::string& category_name)
{
  bool category_is_in_table = false;
  int category_id;
  std::tie(category_is_in_table, category_id, std::ignore, std::ignore) = FindCategoryInTableCategoriesInDatabase(category_name);
  if (category_is_in_table)
  {
    database_manager_->Execute("DELETE FROM Categories WHERE id = ?", category_id);
  }
}
