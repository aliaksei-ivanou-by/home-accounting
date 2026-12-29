#include "include/3_GUI/Window_Main.h"

#include <iostream>
#include <string_view>

int main(int argc, char** argv)
{
  try
  {
    Fl::scheme("gtk+");
    const bool smoke_test = argc == 2 && std::string_view(argv[1]) == "--smoke-test";
    auto repository = std::make_shared<FinanceRepository>(smoke_test ? ":memory:" : "database.db");
    const std::string title = "Finance System";
    Window_Main win(Point(100, 100), Window_Main::initial_width, Window_Main::initial_height, title, repository);
    if (smoke_test)
    {
      if (!win.shown()) return 1;
      Fl::add_timeout(0.1, [](void* window) { static_cast<Window_Main*>(window)->hide(); }, &win);
    }
    return gui_main();
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
