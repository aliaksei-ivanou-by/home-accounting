cmake_minimum_required(VERSION 3.24)
project(HomeAccounting LANGUAGES C CXX)

if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "The bundled FLTK libraries require an x64 MSVC build.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)
add_subdirectory(lib)
add_subdirectory(include)

add_executable(main main.cpp)
target_link_libraries(main PRIVATE GUI)

if(BUILD_TESTING)
  add_subdirectory(test)
endif()
