include(FetchContent)
FetchContent_Declare(fltk
  URL https://codeload.github.com/fltk/fltk/zip/refs/tags/release-1.4.5
  URL_HASH SHA256=44acb437ceec11c776ef64f2025b3b50ac99d5c14ddb11e064532e2bf609b7a0
)
foreach(option IN ITEMS FLUID FLTK_OPTIONS FORMS GL TEST EXAMPLES HTML_DOCS)
  set(FLTK_BUILD_${option} OFF CACHE BOOL "" FORCE)
endforeach()
FetchContent_MakeAvailable(fltk)
