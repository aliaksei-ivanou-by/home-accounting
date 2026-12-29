#ifndef HOMEBOOKKEEPING_1DATAACCESS_DATABASEMANAGER_H_
#define HOMEBOOKKEEPING_1DATAACCESS_DATABASEMANAGER_H_

#include "lib/sqlite/sqlite3.h"

#include <memory>
#include <string>
#include <stdexcept>
#include <plog/Log.h>
#include <plog/Initializers/RollingFileInitializer.h>

class DatabaseManager
{
public:
  explicit DatabaseManager(const char* database_path = "database.db");
  DatabaseManager(const DatabaseManager&) = delete;
  DatabaseManager& operator=(const DatabaseManager&) = delete;
  ~DatabaseManager();

  int SizeOfTable(const std::string& table);
  void CreateTableInDatabase(const std::string& table);
  void CreateAllTablesInDatabase();
  void ClearTableInDatabase(const std::string& table);
  void ClearAllTablesInDatabase();
  bool CheckTableForExistenceInDatabase(const std::string& table);
private:
  sqlite3* database_;
  using Statement = std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)>;
  Statement Prepare(const char* sql) const;
  bool Next(sqlite3_stmt* statement) const;
  static int Bind(sqlite3_stmt* stmt, int index, int value);
  static int Bind(sqlite3_stmt* stmt, int index, double value);
  static int Bind(sqlite3_stmt* stmt, int index, const std::string& value);

  template<class... Args>
  Statement Query(const char* sql, const Args&... args) const
  {
    auto statement = Prepare(sql);
    if (sqlite3_bind_parameter_count(statement.get()) != sizeof...(args))
      throw std::logic_error("Incorrect SQL parameter count");
    int index = 0;
    if (!((Bind(statement.get(), ++index, args) == SQLITE_OK) && ...))
      throw std::runtime_error(sqlite3_errmsg(database_));
    return statement;
  }

  template<class... Args>
  void Execute(const char* sql, const Args&... args) const
  {
    auto statement = Query(sql, args...);
    if (Next(statement.get()))
      throw std::logic_error("Unexpected result row from SQL write");
  }

  friend class ModelDatabase;
  friend class AccountDatabase;
  friend class CategoryDatabase;
  friend class CommentDatabase;
  friend class CurrencyDatabase;
  friend class DescriptionDatabase;
  friend class PayeeDatabase;
  friend class TagDatabase;
  friend class TransactionDatabase;
};

#endif
