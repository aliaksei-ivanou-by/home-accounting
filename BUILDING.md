# Build and test on Windows

Use Visual Studio 2022 or newer with **Desktop development with C++**, the Windows SDK, Git and CMake 3.24 or newer. The project uses C++17 and x64 MSVC.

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

The submodule commits are pinned by the parent repository. The first configure downloads FLTK 1.4.5, SQLite 3.55.0 and (for tests) GoogleTest 1.15.2. CMake verifies archive hashes before extraction. Allow extra time for the first build. For offline use, initialize submodules in advance and point CMake at verified, extracted sources with `-DFETCHCONTENT_SOURCE_DIR_FLTK=...`, `-DFETCHCONTENT_SOURCE_DIR_SQLITE_AMALGAMATION=...` and `-DFETCHCONTENT_SOURCE_DIR_GOOGLETEST=...`. Local overrides bypass archive verification.

## Build, test and run

Run these commands in PowerShell. Use a fresh build directory if you have a cache from the old configuration.

```powershell
cmake -S Development -B build -A x64 -T host=x64
cmake --build build --config Release --parallel 2
ctest --test-dir build -C Release --parallel 2 --output-on-failure --no-tests=error
.\build\Release\main.exe
```

For a Debug build, use `Debug` in both the build and test commands.

The application opens or creates `database.db` in its **working directory**. Use a separate directory with sample data. Tests use in-memory databases and a unique temporary directory for the file-backed transaction test. The GUI test starts the main window with `--smoke-test` and closes it from the FLTK event loop.

## Dependencies and CI

- CMake compiles SQLite and FLTK from source for the requested configuration and uses headers from the pinned plog and magic_enum submodules.
- CMake downloads GoogleTest 1.15.2 and verifies the archive SHA-256. To build only the application without GoogleTest, configure with `-DBUILD_TESTING=OFF` in a separate build directory.
- [GitHub Actions](.github/workflows/ci.yml) builds and tests x64 Debug and Release on Windows. The GUI checks cover startup, shutdown and transaction forms. Other menu handlers need separate testing.

## Reproduce the screenshots

Run `ctest --test-dir build -C Release -R transaction_forms --output-on-failure` after building.
The test renders the main window and three sample forms to `build/test/` using FLTK.
It uses an in-memory database and captures only application widgets.
Review the four PNG files before copying them to [the gallery](Documentation/screenshots/).
The CI test checks that rendering succeeds and verifies balances. It does not compare pixels.

## Security checks

GitHub scans C/C++ and workflow definitions with CodeQL. Dependency review
checks pull requests for newly introduced vulnerable packages. Dependabot
checks GitHub Actions for updates. See [SECURITY.md](SECURITY.md) for private reporting.

The retired Node.js experiment is preserved in Git history at `a350a19`.
The desktop application uses the SQLite C API and requires no npm install.
