#include "include/3_GUI/Window_AddTransactionTransfer.h"
#include "TransactionInput.h"

Window_AddTransactionTransfer::Window_AddTransactionTransfer(
  const std::string& title,
  std::shared_ptr<FinanceRepository> ptrFinanceRepositoryForAdd, Point xy, int w, int h):
  Window{ xy, w, h, title },
  buttonOK{ Point(158, 264), 100, 30, "OK", cbOK },
  buttonCancel{ Point(270, 264), 100, 30, "Cancel", cbCancel },
  button_pushed{ false },
  textAccountFromForAdd{ Point(120, 18), elementSizeWidth, elementSizeHeight, "Account From: " },
  textAccountToForAdd{ Point(120, 51), elementSizeWidth, elementSizeHeight, "Account To: " },
  textAmountForAdd{ Point(120, 84), elementSizeWidth, elementSizeHeight, "Amount: " },
  textDesctiptionForAdd{ Point(120, 117), elementSizeWidth, elementSizeHeight, "Description: " },
  textCategoryForAdd{ Point(120, 150), elementSizeWidth, elementSizeHeight, "Category: " },
  textCommentForAdd{ Point(120, 183), elementSizeWidth, elementSizeHeight, "Comment: " },
  textTagForAdd{ Point(120, 216), elementSizeWidth, elementSizeHeight, "Tag: " },
  ptrFinanceRepository{ ptrFinanceRepositoryForAdd }
{
  attach(buttonOK);
  attach(buttonCancel);
  attach(textAccountFromForAdd);
  attach(textAccountToForAdd);
  attach(textAmountForAdd);
  attach(textDesctiptionForAdd);
  attach(textCategoryForAdd);
  attach(textCommentForAdd);
  attach(textTagForAdd);
}

bool Window_AddTransactionTransfer::wait_for_button()
{
  show();
  button_pushed = false;
  while (shown() && !button_pushed) Fl::wait();
  return button_pushed;
}

void Window_AddTransactionTransfer::cbOK(Address, Address pw)
{
  reference_to<Window_AddTransactionTransfer>(pw).OK();
}

void Window_AddTransactionTransfer::cbCancel(Address, Address pw)
{
  reference_to<Window_AddTransactionTransfer>(pw).Cancel();
}

void Window_AddTransactionTransfer::OK()
try
{
  double amount{};
  if (!transaction_input::parseAmount(textAmountForAdd.get_string(), amount))
  {
    copy_label("Enter a positive amount, e.g. 12.50");
    return;
  }
  const auto from = transaction_input::accountName(textAccountFromForAdd.get_string());
  const auto to = transaction_input::accountName(textAccountToForAdd.get_string());
  if (from.empty() || to.empty() || from == to)
  {
    copy_label("Enter two different accounts");
    return;
  }
  Account accountFrom(from);
  Account accountTo(to);
  Category category(textCategoryForAdd.get_string());
  Comment comment(textCommentForAdd.get_string());
  Description description(textDesctiptionForAdd.get_string());
  Tag tag(textTagForAdd.get_string());
  Status transactionStatus(kEnumStatus::None);
  Type transactionType(kEnumType::Transfer);
  Transaction transaction(accountFrom, accountTo, category, amount, comment, { "" }, description, {}, tag,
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

void Window_AddTransactionTransfer::Cancel()
{
  button_pushed = true;
  hide();
}
