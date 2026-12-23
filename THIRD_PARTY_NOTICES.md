# License scope and third-party notices

## Home Accounting

The [MIT License](LICENSE) covers Aliaksei Ivanou's original code in the following paths, including the build files within them.

- [Application entry point](Development/main.cpp) and [top-level build script](Development/CMakeLists.txt)
- [Models, data access, business logic and GUI](Development/include/)
- [Tests and test configuration](Development/test/)
- [Application constants](Development/lib/constants/) and [library build script](Development/lib/CMakeLists.txt)

The grant excludes third-party material, including any such material in the paths above. The [graphics support code](Development/lib/graph/), prebuilt libraries and [design documents](Documentation/) are outside this grant. Check their individual terms before reuse.

## Bundled software

| Component | Terms and source |
| --- | --- |
| FLTK 1.3.5 | [GNU Library General Public License with FLTK exceptions](Development/lib/FLTK/FLTK/COPYING). The exceptions address linking, subclassing and changes to build files. |
| SQLite 3.35.3 | [SQLite amalgamation](Development/lib/sqlite/sqlite3.c). The SQLite authors dedicate the core code to the [public domain](https://www.sqlite.org/copyright.html). |

The FLTK tree includes additional notices for [IJG JPEG](Development/lib/FLTK/FLTK/jpeg/README), [libpng](Development/lib/FLTK/FLTK/png/LICENSE), [zlib](Development/lib/FLTK/FLTK/zlib/zlib.h), [UTF-8 support](Development/lib/FLTK/FLTK/src/xutf8/COPYING) and [character conversions](Development/lib/FLTK/FLTK/src/xutf8/lcUniConv/COPYRIGHT).

## Dependencies fetched separately

The links below point to the revisions recorded by this project. Check the corresponding notices again when upgrading.

| Component | How it is referenced | License |
| --- | --- | --- |
| magic_enum | Git submodule | [MIT](https://github.com/Neargye/magic_enum/blob/41c916432bfc1a51560f9f165d52ed5c89d4932e/LICENSE) |
| plog | Git submodule | [Mozilla Public License 2.0](https://github.com/SergiusTheBest/plog/blob/914e799d2b08d790f5d04d1c46928586b3a41250/LICENSE) |
| sqlite_orm | Git submodule | [BSD 3-Clause](https://github.com/fnc12/sqlite_orm/blob/1ee0a8653fe57ed4d4f69b5a65839b1861c41d32/LICENSE) |
| GoogleTest 1.10.0 | [Test build](Development/test/CMakeLists.txt) via CMake FetchContent | [BSD 3-Clause](https://github.com/google/googletest/blob/release-1.10.0/LICENSE) |

The historical [Node.js manifest](package.json) and [lockfile](package-lock.json) refer to separately distributed packages. The C++ build does not use npm. See [build notes](BUILDING.md) for details.
