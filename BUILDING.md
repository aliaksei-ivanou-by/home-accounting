# Build and test on Windows

Use Visual Studio 2022 or newer with **Desktop development with C++**, the Windows SDK, Git and CMake 3.24 or newer. The project uses C++17 and the bundled x64 MSVC binaries for FLTK.

## Obtain the sources

```sh
git clone --recurse-submodules https://github.com/aliaksei-ivanou-by/home-accounting.git
cd home-accounting
```

For an existing checkout, sync the submodule URLs and update the dependencies from the repository root.

```sh
git submodule sync --recursive
git submodule update --init --recursive
```

The submodule commits are pinned by the parent repository. FLTK sources and prebuilt Windows libraries are also stored in `Development/lib/FLTK/`.

## Build, test and run

Run these commands in PowerShell. Use a fresh build directory if you have a cache from the old configuration.

```powershell
cmake -S Development -B build -A x64 -T host=x64
cmake --build build --config Release --parallel 2
ctest --test-dir build -C Release --parallel 2 --output-on-failure --no-tests=error
.\build\Release\main.exe
```

For a Debug build, use `Debug` in both the build and test commands. The bundled Debug libraries lack FLTK symbol files, so MSVC may report LNK4099. The application still has its own debug symbols.

The application opens or creates `database.db` in its **working directory**. Use a separate directory with sample data. Tests use in-memory databases and a unique temporary directory for the file-backed transaction test. The GUI test starts the main window with `--smoke-test` and closes it from the FLTK event loop.

## Dependencies and CI

- SQLite is compiled from bundled C source. CMake selects the matching Debug or Release FLTK libraries and uses headers from the pinned plog and magic_enum submodules.
- CMake downloads GoogleTest 1.15.2 and verifies the archive SHA-256. To build only the application without GoogleTest, configure with `-DBUILD_TESTING=OFF` in a separate build directory.
- [GitHub Actions](.github/workflows/ci.yml) builds and tests x64 Debug and Release on Windows. The GUI check covers startup and shutdown. Individual menus and transaction forms require separate testing.

## Node.js dependencies

The root `package.json` and `package-lock.json` declare Sequelize and sqlite3 dependencies. The CMake application uses the SQLite C API and does not invoke npm. No first-party JavaScript entry point was found in the tracked project files outside `node_modules/`.

Installed `node_modules/` files are excluded from Git. The manifests are retained to preserve the dependency record. Do not install Node.js packages merely to build the C++ application; if those dependencies are needed for historical tooling, review that tooling and use the lockfile rather than committing installed packages.
