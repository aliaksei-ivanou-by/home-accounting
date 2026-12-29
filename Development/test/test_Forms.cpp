#include <FL/Fl_Image_Surface.H>
#include "include/3_GUI/Window_Main.h"
#include <FL/Fl_PNG_Image.H>

#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string_view>

namespace {
void require(bool ok, const char* message)
{
  if (!ok) throw std::runtime_error(message);
}

// Draw only the application's widgets. Never capture the user's desktop.
void capture(Fl_Window& window, const char* filename)
{
  Fl::check();
  std::unique_ptr<Fl_RGB_Image> pixels;
  {
    Fl_Image_Surface surface(window.w(), window.h());
    Fl_Surface_Device::push_current(&surface);
    surface.draw(&window);
    pixels.reset(surface.image());
    Fl_Surface_Device::pop_current();
  }
  require(pixels && pixels->d() == 3, "Could not render window");
  require(fl_write_png(filename, pixels.get()) == 0, "Could not save screenshot");
}

void submit(Fl_Window& form, const std::map<std::string, const char*>& values,
            const char* screenshot, bool valid = true)
{
  Fl_Button* ok = nullptr;
  size_t filled = 0;
  for (int i = 0; i < form.children(); ++i)
  {
    auto* widget = form.child(i);
    const std::string label = widget->label() ? widget->label() : "";
    if (label == "OK") ok = dynamic_cast<Fl_Button*>(widget);
    if (auto* input = dynamic_cast<Fl_Input*>(widget))
    {
      input->value(values.at(label));
      ++filled;
    }
  }
  require(ok && filled == values.size(), "Unexpected transaction form fields");
  if (screenshot) capture(form, screenshot);
  ok->do_callback();
  require(bool(form.shown()) != valid, valid ? "Form did not close" : "Invalid input accepted");
}
}

int main(int argc, char** argv)
try
{
  Fl::scheme("gtk+");
  const bool save = argc == 2 && std::string_view(argv[1]) == "--screenshots";
  auto repo = std::make_shared<FinanceRepository>(":memory:");
  const bool tutorial = argc == 2 && std::string_view(argv[1]) == "--tutorial";
  if (!tutorial)
  {
    repo->AddAccount(Account("Checking", 100.0));
    repo->AddAccount(Account("Savings", 50.0));
  }
  const double checking = tutorial ? 0.0 : 100.0;
  const double savings = tutorial ? 0.0 : 50.0;
  if (save)
  {
    const std::string title = "Finance System";
    Window_Main main_window(Point(100, 100), Window_Main::initial_width, Window_Main::initial_height, title, repo);
    capture(main_window, "main.png");
    main_window.hide();
  }
  {
    Window_AddTransactionIncome income("Add Income", repo);
    submit(income, {{"Account: ", "Checking"}, {"Amount: ", "75.00"},
                    {"Description: ", "Weekend workshop"}, {"Payee: ", "Studio"},
                    {"Category: ", "Teaching"}, {"Comment: ", "May class"}, {"Tag: ", "Freelance"}},
           save ? "income.png" : nullptr);
    require(repo->GetAccountAmount("Checking") == checking + 75.0, "Incorrect income balance");
  }
  {
    Window_AddTransactionExpense expense("Add Expense", repo);
    submit(expense, {{"Account: ", "Checking"}, {"Amount: ", "12.50"},
                     {"Description: ", "Lunch"}, {"Payee: ", "Corner Cafe"},
                     {"Category: ", "Food"}, {"Comment: ", "Friday lunch"}, {"Tag: ", "Work"}},
           save ? "expense.png" : nullptr);
    require(repo->GetAccountAmount("Checking") == checking + 62.5, "Incorrect expense balance");
  }
  {
    Window_AddTransactionTransfer transfer("Add Transfer", repo);
    std::map<std::string, const char*> fields{{"Account From: ", "Checking"}, {"Account To: ", "Savings"},
                      {"Amount: ", "40.00"}, {"Description: ", "Monthly savings"},
                      {"Category: ", "Transfer"}, {"Comment: ", "Reserve fund"}, {"Tag: ", "Savings"}};
    if (!tutorial)
    {
      for (const char* invalid : {"", "0", "-1", "nan", "inf", "12.5abc", "1e90"})
      {
        fields["Amount: "] = invalid;
        submit(transfer, fields, nullptr, false);
      }
      fields["Amount: "] = "40.00";
      for (const char* invalid : {" ", "Checking", " Checking "})
      {
        fields["Account To: "] = invalid;
        submit(transfer, fields, nullptr, false);
      }
      require(repo->GetAccountAmount("Checking") == 162.5 &&
              repo->GetAccountAmount("Savings") == 50, "Rejected transfer changed balances");
      fields["Account To: "] = "Savings";
    }
    submit(transfer, fields, save ? "transfer.png" : nullptr);
    require(repo->GetAccountAmount("Checking") == checking + 22.5, "Transfer must debit the source");
    require(repo->GetAccountAmount("Savings") == savings + 40.0, "Transfer must credit the destination");
  }
  {
    Window_AddTransactionExpense expense("Cancel expense", repo);
    Fl::add_timeout(0, [](void* window) { static_cast<Fl_Window*>(window)->do_callback(); },
                    static_cast<Fl_Window*>(&expense));
    require(!expense.wait_for_button(), "Window close must cancel the form");
  }
  return 0;
}
catch (const std::exception& error)
{
  std::cerr << error.what() << '\n';
  return 1;
}
