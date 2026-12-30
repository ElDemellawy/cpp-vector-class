# C++ Vector Class

[![build-and-test](https://github.com/ElDemellawy/cpp-vector-class/actions/workflows/build.yml/badge.svg)](https://github.com/ElDemellawy/cpp-vector-class/actions/workflows/build.yml)

A dense `double` vector for linear algebra, written in modern C++ **with manual memory management**: a raw `new[]`/`delete[]` buffer and the full **rule of five**. It's a small exercise in resource ownership, move semantics and operator overloading. A unit test suite runs under AddressSanitizer and UBSan to prove that the memory handling is correct.

## Features

- **Construction:** `Vector(n)` (zeros), `Vector(n, value)` and `Vector{1.0, 2.0, 3.0}` (initializer list)
- **Rule of five:**
  - deep-copy constructor and copy assignment, safe for self-assignment
  - `noexcept` move constructor and move assignment, which leave the source empty
  - a destructor that frees the buffer
- **Arithmetic:**
  - element-wise `+`, `-` and `*` (Hadamard product)
  - compound `+=`, `-=` and `*=`
  - `dot()` for the scalar product, implemented with `std::accumulate`
- **Comparison:** `==` and `!=`, where vectors of different sizes are never equal
- **Stream I/O:** `operator<<` prints space-separated values. `operator>>` reads `size()` values and throws `std::runtime_error` on bad input.
- **Iterators:** `begin()` and `end()`, so a Vector works with range-for and `<algorithm>`
- **`swap`:** a friend function that swaps in O(1)
- **Size checks:** size mismatches in the arithmetic operators are caught with `assert`

```cpp
#include "Vector.h"

Vector a{1.0, 2.0, 3.0};
Vector b(3, 2.0);

Vector c = a + b;          // 3 4 5
c *= a;                    // 3 8 15
double d = a.dot(b);       // 12

for (double& x : c) x /= 2.0;
std::cout << c << '\n';    // 1.5 4 7.5
```

## Project structure

```
include/Vector.h        class interface
src/Vector.cpp          implementation
tests/test_vector.cpp   31 unit checks: construction, copy/move semantics, arithmetic, streams, iteration
Makefile
```

## Build and test

You need a C++17 compiler (g++ or clang++).

```bash
make test        # build and run the unit tests
make sanitize    # same tests with -fsanitize=address,undefined
make clean
```

```
$ make test
31/31 checks passed
```

CI runs both targets on Linux and macOS for every push.

## License

[MIT](LICENSE) © 2026 Mohamed Eldemellawy
