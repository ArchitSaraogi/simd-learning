# SIMD Learning Playground

A hands-on C++ project for learning **SIMD (Single Instruction, Multiple Data)** programming using Google's Highway library.

The purpose of this project is to understand how SIMD works, implement common mathematical operations using scalar C++ and SIMD, and benchmark their performance.

This repository is also a learning exercise in understanding real-world C++ project structures, header files, compilation, linking, CMake, and external libraries.

---

## 1. Project Overview

Modern CPUs can perform operations on multiple data elements simultaneously using SIMD instructions.

Consider two arrays:

```cpp
float a[] = {1, 2, 3, 4};
float b[] = {5, 6, 7, 8};
```

### Scalar computation

A conventional scalar implementation processes one element at a time:

```cpp
for (int i = 0; i < 4; i++) {
    out[i] = a[i] + b[i];
}
```

Conceptually:

```text
1 + 5
2 + 6
3 + 7
4 + 8
```

### SIMD computation

SIMD allows a CPU instruction to operate on multiple values simultaneously.

Conceptually:

```text
[1, 2, 3, 4]
[5, 6, 7, 8]
----------------
[6, 7, 8, 12]
```

The actual number of values processed together depends on the CPU's vector instruction capabilities and the data type.

### Project objective

Implement both scalar and SIMD versions of mathematical operations, then compare:

- Execution time
- Speedup
- Numerical accuracy
- Performance across different operations

---

## 2. Project Structure

```text
simd-learning/
│
├── CMakeLists.txt
│
├── README.md
│
├── main.cpp
│
├── simd.cpp
│
├── operations.h
│
├── third_party/
│   └── highway/
│       ├── CMakeLists.txt
│       ├── hwy/
│       ├── contrib/
│       └── ...
│
└── build/
    ├── CMakeCache.txt
    ├── CMakeFiles/
    ├── Makefile
    └── simd_test
```

### What does each file do?

| File / Directory | Purpose |
|---|---|
| `main.cpp` | Entry point of the application and benchmark driver |
| `simd.cpp` | SIMD implementation using Google Highway |
| `operations.h` | Shared declarations and operation definitions |
| `CMakeLists.txt` | Instructions describing how to build the project |
| `third_party/highway/` | External Google Highway library |
| `build/` | Generated build files and executable |

---

## 3. Understanding the C++ Source Files

### 3.1 `main.cpp` — The entry point

Every normal C++ executable starts execution from the `main()` function.

```cpp
int main() {
    // Program starts here

    return 0;
}
```

In this project, `main.cpp` acts as the controller of the application.

Its responsibilities include:

1. Creating input arrays.
2. Calling scalar implementations.
3. Calling SIMD implementations.
4. Measuring execution time.
5. Comparing the results.
6. Printing benchmark results.

Conceptually:

```cpp
int main() {
    create_arrays();

    run_scalar();
    run_highway();

    compare_results();

    return 0;
}
```

Why separate this from the SIMD implementation?

Because benchmarking and implementing an algorithm are different responsibilities.

The benchmark driver should not need to know the internal details of how Highway performs vector operations.

### 3.2 `simd.cpp` — SIMD implementation

This file contains the actual SIMD operations.

It uses Google's Highway library.

A simplified example:

```cpp
const hn::ScalableTag<float> d;

const auto x = hn::LoadU(d, a + i);
const auto y = hn::LoadU(d, b + i);

const auto result = hn::Add(x, y);

hn::StoreU(result, d, out + i);
```

Explanation:

| Instruction | Meaning |
|---|---|
| `ScalableTag<float>` | Describes a vector of floating-point values |
| `Lanes(d)` | Returns the number of elements in the vector |
| `LoadU` | Loads values from memory into a vector |
| `Add` | Adds corresponding vector elements |
| `StoreU` | Stores the vector result back into memory |

#### Why does Highway use `foreach_target.h`?

Highway supports multiple CPU instruction sets.

Different CPUs may support different SIMD capabilities, such as:

- SSE
- AVX2
- AVX-512
- ARM NEON

Highway's target-dispatch mechanism can compile implementations for multiple supported targets and select a suitable implementation at runtime.

That is why `simd.cpp` contains special macros and namespaces.

### 3.3 `operations.h` — Shared declarations

This is a header file.

Header files allow different source files to share declarations.

Current example:

```cpp
#pragma once

namespace simd_project {

enum class Op {
    Add, Sub, Mul, Div,
    Min, Max, AbsDiff, Sqrt, FMA
};

}
```

This defines an enumeration called `Op`.

An enumeration is a custom type containing a fixed set of named values.

For example:

```cpp
Op operation = Op::Add;
```

Both `main.cpp` and `simd.cpp` need to understand the `Op` type.

Instead of defining it independently in both files, we define it once and include it:

```cpp
#include "operations.h"
```

**Important:** A header is not normally compiled as an independent source file. It is included by source files that need its declarations.

---

## 4. Understanding CMake

### What is CMake?

CMake is a build-system generator.

It reads project configuration and generates build files for tools such as Make or Ninja.

It is not itself a C++ compiler.

### Why do we need CMake?

For a tiny C++ program, we could compile manually:

```bash
g++ main.cpp simd.cpp -o simd_test
```

But real projects often contain:

- Many source files
- External libraries
- Header directories
- Different compilation options
- Platform-specific configuration
- Complex linking requirements

Managing all these manually becomes difficult.

CMake automates much of this process.

### Build workflow

```text
C++ source files
       |
       v
CMakeLists.txt
       |
       v
CMake generates build files
       |
       v
Make / Ninja
       |
       v
GCC compiler
       |
       v
Linker
       |
       v
Executable
```

### Understanding our `CMakeLists.txt`

Current configuration:

```cmake
cmake_minimum_required(VERSION 3.16)

project(SIMDLearning LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(HWY_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
set(HWY_ENABLE_EXAMPLES OFF CACHE BOOL "" FORCE)
set(HWY_ENABLE_CONTRIB OFF CACHE BOOL "" FORCE)
set(HWY_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)

add_subdirectory(third_party/highway)

add_executable(simd_test main.cpp simd.cpp)

target_include_directories(simd_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(simd_test PRIVATE hwy)

target_compile_options(simd_test PRIVATE -O3)
```

Explanation:

**1. Minimum CMake version**

```cmake
cmake_minimum_required(VERSION 3.16)
```

Specifies the minimum required CMake version.

**2. Project declaration**

```cmake
project(SIMDLearning LANGUAGES CXX)
```

Defines the project name and specifies that it uses C++.

**3. C++ standard**

```cmake
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
```

Specifies C++17 as the required language standard.

**4. Highway configuration**

```cmake
set(HWY_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
set(HWY_ENABLE_EXAMPLES OFF CACHE BOOL "" FORCE)
set(HWY_ENABLE_CONTRIB OFF CACHE BOOL "" FORCE)
set(HWY_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
```

Disables optional Highway components that are not needed for this project.

**5. Include Highway's build configuration**

```cmake
add_subdirectory(third_party/highway)
```

Tells CMake to include the Highway project as part of our build.

**6. Create executable**

```cmake
add_executable(simd_test main.cpp simd.cpp)
```

Creates an executable called `simd_test` using the two C++ source files.

**7. Header search directory**

```cmake
target_include_directories(simd_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)
```

Tells the compiler where to find our project's headers, such as `operations.h`.

**8. Link Highway**

```cmake
target_link_libraries(simd_test PRIVATE hwy)
```

Links the Highway library to our executable.

**9. Optimization**

```cmake
target_compile_options(simd_test PRIVATE -O3)
```

Enables GCC's `-O3` optimization level for our executable.

This is useful for performance experiments because we want the compiler to optimize the scalar implementation too.

---

## 5. Understanding `third_party/`

```text
third_party/
    highway/
```

This is a common convention in C++ projects.

It contains external dependencies used by the application.

Google Highway is not code written as part of this learning project. It is an external library that provides portable SIMD abstractions.

We cloned it into our repository:

```bash
git clone https://github.com/google/highway.git third_party/highway
```

Keeping dependencies separate makes the project easier to organize and maintain.

---

## 6. Understanding the `build/` Directory

The build directory is generated by CMake.

It contains intermediate build files and compiled outputs.

For example:

```text
build/
├── CMakeCache.txt
├── CMakeFiles/
├── Makefile
└── simd_test
```

| Item | Meaning |
|---|---|
| `CMakeCache.txt` | Stores configuration information |
| `CMakeFiles/` | Internal CMake-generated build information |
| `Makefile` | Instructions used by Make |
| `simd_test` | Compiled executable |

Generally, do not edit these generated files manually.

You can regenerate the directory if needed.

---

## 7. Understanding the C++ Build Process

There are four important concepts.

### 7.1 Preprocessing

The preprocessor handles directives such as:

```cpp
#include "operations.h"
```

It processes header inclusions and macros before compilation.

### 7.2 Compilation

The compiler translates C++ source code into machine-level object code.

For example:

```text
main.cpp  -> main.o
simd.cpp  -> simd.o
```

### 7.3 Linking

The linker combines compiled object code and libraries.

It resolves references between functions and external dependencies.

For example, `main.cpp` can call a function implemented in `simd.cpp` because the linker connects the two.

### 7.4 Executing

The final output is an executable:

```bash
./build/simd_test
```

The operating system loads and executes the program.

---

## 8. Essential Commands

Run these commands from the project root:

```bash
cd ~/simd-learning
```

### Configure

```bash
cmake -S . -B build
```

- `-S .` means the current directory is the source directory.
- `-B build` means generated build files go into `build/`.

### Compile

```bash
cmake --build build -j$(nproc)
```

- `--build build` builds the configured project.
- `-j` enables parallel compilation.
- `$(nproc)` returns the number of available processing units.

### Run

```bash
./build/simd_test
```

### Clean rebuild

```bash
cmake --build build --clean-first -j$(nproc)
```

This cleans previous build outputs before rebuilding.

### Remove and regenerate the build directory

```bash
rm -rf build
cmake -S . -B build
cmake --build build -j$(nproc)
```

Only remove `build/`, not your source files or `third_party/highway/`.

---

## 9. Important Terminology

| Term | Meaning |
|---|---|
| C++ source file | A `.cpp` file containing implementation |
| Header file | A `.h` file containing declarations and shared definitions |
| Compiler | Translates source code into object code |
| Linker | Combines compiled code and libraries |
| Executable | A program that the operating system can run |
| Library | Reusable code that other programs can use |
| Dependency | An external component required by a project |
| Build system | Automates compilation and linking |
| CMake | Generates build-system files |
| SIMD | Single Instruction, Multiple Data |
| Scalar | Processing one data element at a time |
| Vector | A collection of data elements processed together |
| Benchmark | A performance measurement experiment |

### Remember the distinction

- **CMake:** Build-system generator.
- **GCC:** C++ compiler.
- **Make:** Build tool.
- **Google Highway:** SIMD library.
- **`main.cpp`:** Application entry point.
- **`simd.cpp`:** SIMD implementation.

---

## 10. Learning Roadmap

The following is the order in which I want to understand this project.

- [ ] Understand scalar versus SIMD execution.
- [ ] Understand C++ source files and header files.
- [ ] Understand `#include`, declarations and definitions.
- [ ] Understand compilation and linking.
- [ ] Understand CMake and its basic commands.
- [ ] Understand Highway vector types and `ScalableTag`.
- [ ] Understand vector loads and stores.
- [ ] Understand arithmetic operations.
- [ ] Understand vector masks and conditional selection.
- [ ] Understand reductions such as minimum, maximum and sum.
- [ ] Understand vector loops and scalar tail handling.
- [ ] Understand Highway target dispatch.
- [ ] Benchmark scalar versus SIMD implementations.
- [ ] Investigate the effect of compiler optimization.
- [ ] Apply the knowledge to a real project such as KDE KStars.

---

## 11. Useful References

### C++ and build systems

- [LearnCpp](https://www.learncpp.com/)
- [CMake Tutorial](https://cmake.org/cmake/help/latest/guide/tutorial/)
- [GCC Documentation](https://gcc.gnu.org/onlinedocs/)

### SIMD and Highway

- [Google Highway GitHub](https://github.com/google/highway)
- [Google Highway Documentation](https://google.github.io/highway/en/master/)
- [Compiler Explorer](https://godbolt.org/)

---

## 12. Main Objective

The goal is not merely to obtain a faster benchmark result.

The goal is to understand:

1. How CPUs process data.
2. How compilers translate C++ into machine instructions.
3. How SIMD instructions improve computational performance.
4. How to write portable SIMD code using Highway.
5. How to benchmark and verify optimizations correctly.
6. How to apply these concepts to real-world C++ projects, particularly KDE KStars.

**Learning principle:** Understand the implementation, measure its performance, verify its correctness, and only then claim an optimization.