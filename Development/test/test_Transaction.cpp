#include <gtest/gtest.h>
#include <filesystem>
#include <random>

#include "include/2_BusinessLogic/FinanceRepository.h"

TEST(TransactionTest, PersistsRelatedRecordsAndRollsBackFailedInsert)
{
  namespace fs = std::filesystem;
  const auto folder = fs::temp_directory_path() / ("home-accounting-" + std::to_string(std::random_device{}()));
  ASSERT_TRUE(fs::create_directory(folder));
  const auto file = folder / "test.db";
  const auto path = file.u8string();
  {
    FinanceRepository repo(path.c_str());
    const Account wallet("Wallet", 100.0);
    const Category category("Food");
    repo.AddCategory(Category(category));
    auto expense = [&] {
      return Transaction(wallet, category, 12.5, Comment("Lunch"), Currency("Euro", "EUR"),
                         Description("Cafe"), Payee("Shop"), Tag("Meal"),
                         Status(kEnumStatus::None), Type(kEnumType::Expense));
    };
    repo.AddTransaction(expense());
    EXPECT_DOUBLE_EQ(repo.GetAccountAmount("Wallet"), 87.5);

    sqlite3* raw = nullptr;
    ASSERT_EQ(sqlite3_open(path.c_str(), &raw), SQLITE_OK);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    const char* query =
      "SELECT count(*) FROM Transactions t JOIN Comments c ON t.comment=c.id "
      "JOIN Currencies u ON t.currency=u.id WHERE c.name='Lunch' AND u.code='EUR' "
      "AND t.type='1' AND t.status='3' AND t.amount=12.5";
    sqlite3_stmt* row = nullptr;
    ASSERT_EQ(sqlite3_prepare_v2(db.get(), query, -1, &row, nullptr), SQLITE_OK);
    std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)> statement(row, sqlite3_finalize);
    ASSERT_EQ(sqlite3_step(statement.get()), SQLITE_ROW);
    EXPECT_EQ(sqlite3_column_int(statement.get(), 0), 1);
    statement.reset();

    ASSERT_EQ(sqlite3_exec(db.get(),
      "CREATE TRIGGER reject_insert BEFORE INSERT ON Transactions "
      "BEGIN SELECT RAISE(ABORT, 'simulated failure'); END", nullptr, nullptr, nullptr), SQLITE_OK);
    EXPECT_THROW(repo.AddTransaction(expense()), std::runtime_error);
    EXPECT_DOUBLE_EQ(repo.GetAccountAmount("Wallet"), 87.5);
  }
  EXPECT_TRUE(fs::remove(file));
  EXPECT_TRUE(fs::remove(folder));
}

TEST(TransactionTest, SettersKeepEnumAndNameInSync)
{
  Type type;
  type.SetName("Income");
  EXPECT_EQ(type.GetType(), kEnumType::Income);
  type.SetType(kEnumType::Transfer);
  EXPECT_EQ(type.GetName(), "Transfer");
  Status status;
  status.SetStatus(kEnumStatus::Cleared);
  EXPECT_EQ(status.GetName(), "Cleared");
}
