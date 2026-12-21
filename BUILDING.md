# Build layout and status

The C++ application is configured from `Development/CMakeLists.txt`, rather than the repository root. The historical configuration targets Windows/MSVC and uses FLTK, SQLite, plog, magic_enum and GoogleTest.

## Obtain the sources

```sh
git clone --recurse-submodules git@github.com:aliaksei-ivanou-by/home-accounting.git
```

For an existing checkout:

```sh
git submodule update --init --recursive
```

The submodule commits are pinned by the parent repository. FLTK sources and prebuilt Windows libraries are also stored in `Development/lib/FLTK/`.

## Existing CMake entry points

The intended configure, build and test commands are:

```sh
cmake -S Development -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

These commands describe the existing layout; a successful current-toolchain build has not been established. A configure attempt with CMake 4.3.4 stopped at the top-level `cmake_minimum_required(VERSION 3.0)` because compatibility with policy versions below 3.5 has been removed. No compilation or tests were reached.

The configuration also retains `/std:c++latest`, the old `Home_Bookkeeping` project name and both Debug/Release FLTK library paths. Modernising and validating the complete build, including bundled dependencies, remains a separate task.

## Node.js dependencies

The root `package.json` and `package-lock.json` declare Sequelize and sqlite3 dependencies. The CMake application uses the SQLite C API and does not invoke npm. No first-party JavaScript entry point was found in the tracked project files outside `node_modules/`.

Installed `node_modules/` files are excluded from Git. The manifests are retained to preserve the dependency record. Do not install Node.js packages merely to build the C++ application; if those dependencies are needed for historical tooling, review that tooling and use the lockfile rather than committing installed packages.
