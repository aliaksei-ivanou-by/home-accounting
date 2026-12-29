# Use the matching x64 binaries and headers shipped with this project.
add_library(fltk INTERFACE)
target_include_directories(fltk INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/FLTK")
foreach(component IN ITEMS fltk_images fltk_jpeg fltk_png fltk_z fltk)
  target_link_libraries(fltk INTERFACE
    debug "${CMAKE_CURRENT_SOURCE_DIR}/FLTK_lib_Debug/${component}d.lib"
    optimized "${CMAKE_CURRENT_SOURCE_DIR}/FLTK_lib_Release/${component}.lib"
  )
endforeach()
target_link_libraries(fltk INTERFACE comctl32 ws2_32)
