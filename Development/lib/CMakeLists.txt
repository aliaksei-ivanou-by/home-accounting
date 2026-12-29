foreach(header IN ITEMS magic_enum/include/magic_enum.hpp plog/include/plog/Log.h)
  if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${header}")
    message(FATAL_ERROR "Missing ${header}. Run git submodule update --init --recursive")
  endif()
endforeach()

add_library(project_headers INTERFACE)
target_include_directories(project_headers INTERFACE
  "${PROJECT_SOURCE_DIR}"
  "${CMAKE_CURRENT_SOURCE_DIR}/magic_enum/include"
  "${CMAKE_CURRENT_SOURCE_DIR}/plog/include"
)

add_subdirectory(sqlite)
add_subdirectory(FLTK)
add_subdirectory(graph)
