#include "include/3_GUI/Window_AddTransactionExpense.h"
#include "TransactionInput.h"

Window_AddTransactionExpense::Window_AddTransactionExpense(const std::string& title,
  std::shared_ptr<FinanceRepository> ptrFinanceRepositoryForAdd, Point xy, int w, int h) :
  Window{ xy, w, h, title },
  buttonOK{ Point(158, 264), 100, 30, "OK", cbWindow_AddTransactionExpense_OK },
  buttonCancel{ Point(270, 264), 100, 30, "Cancel", cbWindow_AddTransactionExpense_Cancel },
  button_pushed{ false },
  textAccountForAdd{ Point(120, 18), elementSizeWidth, elementSizeHeight, "Account: " },
  textAmountForAdd{ Point(120, 51), elementSizeWidth, elementSizeHeight, "Amount: " },
  textDesctiptionForAdd{ Point(120, 84), elementSizeWidth, elementSizeHeight, "Description: " },
  textPayeeForAdd{ Point(120, 117), elementSizeWidth, elementSizeHeight, "Payee: " },
  textCategoryForAdd{ Point(120, 150), elementSizeWidth, elementSizeHeight, "Category: " },
  textCommentForAdd{ Point(120, 183), elementSizeWidth, elementSizeHeight, "Comment: " },
  textTagForAdd{ Point(120, 216), elementSizeWidth, elementSizeHeight, "Tag: " },
  ptrFinanceRepository{ ptrFinanceRepositoryForAdd }
{
  attach(buttonOK);
  attach(buttonCancel);
  attach(textAccountForAdd);
  attach(textAmountForAdd);
  attach(textDesctiptionForAdd);
  attach(textPayeeForAdd);
  attach(textCategoryForAdd);
  attach(textCommentForAdd);
  attach(textTagForAdd);
}

bool Window_AddTransactionExpense::wait_for_button()
{
  show();
  button_pushed = false;
  while (shown() && !button_pushed) Fl::wait();
  return button_pushed;
}

void Window_AddTransactionExpense::cbWindow_AddTransactionExpense_OK(Address, Address pw)
{
  reference_to<Window_AddTransactionExpense>(pw).Window_AddTransactionExpense_OK();
}

void Window_AddTransactionExpense::cbWindow_AddTransactionExpense_Cancel(Address, Address pw)
{
  reference_to<Window_AddTransactionExpense>(pw).Window_AddTransactionExpense_Cancel();
}

void Window_AddTransactionExpense::Window_AddTransactionExpense_OK()
try
{
  double amount{};
  if (!transaction_input::parseAmount(textAmountForAdd.get_string(), amount))
  {
    copy_label("Enter a positive amount, e.g. 12.50");
    return;
  }
  const auto name = transaction_input::accountName(textAccountForAdd.get_string());
  if (name.empty())
  {
    copy_label("Enter an account name");
    return;
  }
  Account account(name);
  Category category(std::string(textCategoryForAdd.get_string()));
  if (category.GetName() == "")
  {
    category = Category();
  }
  Comment comment(std::string(textCommentForAdd.get_string()));
  if (comment.GetName() == "")
  {
    comment = Comment();
  }
  Description description(std::string(textDesctiptionForAdd.get_string()));
  if (description.GetName() == "")
  {
    description = Description();
  }
  Payee payee(std::string(textPayeeForAdd.get_string()));
  if (payee.GetName() == "")
  {
    payee = Payee();
  }
  Tag tag(std::string(textTagForAdd.get_string()));
  if (tag.GetName() == "")
  {
    tag = Tag();
  }
  Status transactionStatus(kEnumStatus::None);
  Type transactionType(kEnumType::Expense);
  Transaction transaction(account, category, amount, comment, { "" }, description, payee, tag,
    transactionStatus, transactionType);
  ptrFinanceRepository->AddTransaction(std::move(transaction));
  button_pushed = true;
  hide();
}
catch (...)
{
  PLOG_ERROR << "Could not save transaction";
  copy_label("Could not save transaction. Check the fields.");
}

void Window_AddTransactionExpense::Window_AddTransactionExpense_Cancel()
{
  button_pushed = true;
  hide();
}
