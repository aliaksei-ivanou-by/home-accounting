include(FetchContent)
FetchContent_Declare(googletest
  URL https://codeload.github.com/google/googletest/zip/refs/tags/v1.15.2
  URL_HASH SHA256=f179ec217f9b3b3f3c6e8b02d3e7eda997b49e4ce26d6b235c9053bec9c0bf9f
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(
    tests
    "test_Main.cpp"
    "test_Tag.cpp"
    "test_Payee.cpp"
    "test_Description.cpp"
    "test_Comment.cpp"
    "test_Category.cpp"
    "test_Currency.cpp"
    "test_Account.cpp"
    "test_Transaction.cpp"
    )

target_link_libraries(tests PRIVATE BusinessLogic GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(tests PROPERTIES LABELS unit TIMEOUT 30)

add_test(NAME gui_startup COMMAND main --smoke-test)
set_tests_properties(gui_startup PROPERTIES LABELS gui TIMEOUT 20)

add_executable(form_tests test_Forms.cpp)
target_link_libraries(form_tests PRIVATE GUI)
add_test(NAME transaction_forms COMMAND form_tests --screenshots)
add_test(NAME first_transactions COMMAND form_tests --tutorial)
set_tests_properties(transaction_forms first_transactions PROPERTIES LABELS gui TIMEOUT 20)
