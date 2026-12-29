#include "include/1_DataAccess/TagDatabase.h"

TagDatabase::TagDatabase(DatabaseManager* database_manager)
{
  database_manager_ = database_manager;
}

void TagDatabase::CreateTableTagsInDatabase()
{
  database_manager_->CreateTableInDatabase("Tags");
}

void TagDatabase::ClearTableTagsInDatabase()
{
  database_manager_->ClearTableInDatabase("Tags");
}

void TagDatabase::InsertTagToTableTagsInDatabase(Tag&& model)
{
  bool model_in_database;
  int model_id;
  int model_counter;
  std::tie(model_in_database, model_id, std::ignore, model_counter) = FindTagInTableTagsInDatabase(model.GetName());
  if (model_in_database)
  {
    database_manager_->Execute("UPDATE Tags SET counter = counter + 1 WHERE id = ?", model_id);
    return;
  }
  else
  {
    database_manager_->Execute("INSERT INTO Tags(name, counter) VALUES(?, 1)", model.GetName());
    return;
  }
}

void TagDatabase::InsertTagsToTableTagsInDatabase(TagRepository&& repository)
{
  for (auto i = repository.Begin(); i != repository.End(); ++i)
  {
    InsertTagToTableTagsInDatabase(std::move(*i->first));
  }
}

std::tuple<bool, int, Tag, int> TagDatabase::FindTagInTableTagsInDatabase(const std::string& model_name)
{
  auto statement = database_manager_->Query("SELECT * FROM Tags WHERE name = ?", model_name);
  while (database_manager_->Next(statement.get()))
  {
    int model_id = (sqlite3_column_int(statement.get(), 0));
    const unsigned char* model_name_char = (sqlite3_column_text(statement.get(), 1));
    int model_counter = (sqlite3_column_int(statement.get(), 2));
    if (reinterpret_cast<const char*>(model_name_char) == model_name)
    {
      Tag tag((reinterpret_cast<const char*>(model_name_char)));
      PLOG_INFO << "Tag with name " << model_name << " is found in table 'Tags' in database";
      return std::make_tuple(true, model_id, tag, model_counter);
    }
  }
  PLOG_INFO << "Tag with name " << model_name << " isn't found in table 'Tags' in database";
  return std::make_tuple(false, 0, Tag(), 0);
}

void TagDatabase::SetTagName(const std::string& model_name, const std::string& name)
{
  bool model_is_in_table = false;
  int model_id;
  Tag model;
  int model_counter;
  std::tie(model_is_in_table, model_id, model, model_counter) = FindTagInTableTagsInDatabase(model_name);
  if (model_is_in_table)
  {
    database_manager_->Execute("UPDATE Tags SET name = ? WHERE id = ?", name, model_id);
  }
}

std::string TagDatabase::GetTagName(const std::string& model_name)
{
  bool model_is_in_table = false;
  Tag model;
  std::tie(model_is_in_table, std::ignore, model, std::ignore) = FindTagInTableTagsInDatabase(model_name);
  if (model_is_in_table)
  {
    return model.GetName();
  }
  throw std::out_of_range("Record not found: " + model_name);
}

void TagDatabase::RemoveTagFromTableTagsInDatabase(const std::string& tag_name)
{
  bool tag_is_in_table = false;
  int tag_id;
  std::tie(tag_is_in_table, tag_id, std::ignore, std::ignore) = FindTagInTableTagsInDatabase(tag_name);
  if (tag_is_in_table)
  {
    database_manager_->Execute("DELETE FROM Tags WHERE id = ?", tag_id);
  }
}
