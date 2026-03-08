# textstats

A production-style sample C++ repository showing:

- multiple C++ source files
- one third-party dependency (`fmt`)
- CMake build
- CTest-based tests
- GitHub Actions CI for push/PR to `main`
- CPack release packaging
- GitHub Release publishing on version tags

## Repository layout

```text
.
├── .clang-format
├── .github/
│   └── workflows/
│       ├── ci.yml
│       └── release.yml
├── cmake/
│   ├── CompilerWarnings.cmake
│   ├── Sanitizers.cmake
│   └── textstatsConfig.cmake.in
├── include/textstats/stats.h
├── src/
│   ├── formatter.cpp
│   ├── main.cpp
│   └── stats.cpp
├── tests/test_stats.cpp
├── CMakeLists.txt
└── LICENSE
```

## What the app does

```bash
./textstats "hello github actions"
```

Example output:

```text
lines: 1
words: 3
chars: 20
```

## Local build

### Linux / macOS

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
cpack --config build/CPackConfig.cmake
```

### Windows (Developer PowerShell)

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
cpack --config build/CPackConfig.cmake -C Release
```

## CI behavior

### On pull request to `main`

`ci.yml` runs:

1. configure with CMake
2. build Debug and Release
3. run CTest
4. package Release artifacts
5. run formatting check

### On push to `main`

Same validation as PR.

### On tag push like `v1.2.0`

`release.yml` runs:

1. configure Release build
2. build
3. test
4. package
5. publish GitHub Release with attached artifacts

## Suggested Git flow

```bash
git checkout -b feature/my-change
# edit code
git add .
git commit -m "Add feature"
git push origin feature/my-change
# open PR to main
```

After merge:

```bash
git checkout main
git pull
git tag v1.2.0
git push origin v1.2.0
```

This is the typical production approach: CI on every PR/push, release only on signed-off version tags.
