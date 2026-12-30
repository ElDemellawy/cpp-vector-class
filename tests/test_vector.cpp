// Unit tests for Vector. Uses only the standard library; returns non-zero on failure.
#include "Vector.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

static int failures = 0;
static int checks = 0;

#define CHECK(cond)                                                              \
    do {                                                                         \
        ++checks;                                                                \
        if (!(cond)) {                                                           \
            ++failures;                                                          \
            std::cerr << __FILE__ << ":" << __LINE__ << "  FAILED: " #cond "\n"; \
        }                                                                        \
    } while (0)

static void testConstruction() {
    Vector zeros(3);
    CHECK(zeros.size() == 3);
    CHECK(std::all_of(zeros.begin(), zeros.end(), [](double v) { return v == 0.0; }));

    Vector filled(4, 2.5);
    CHECK(filled.size() == 4);
    CHECK(std::all_of(filled.begin(), filled.end(), [](double v) { return v == 2.5; }));

    Vector list{1.0, 2.0, 3.0};
    CHECK(list.size() == 3);
    CHECK(*list.begin() == 1.0 && *(list.end() - 1) == 3.0);

    Vector empty(0);
    CHECK(empty.size() == 0 && empty.begin() == empty.end());
}

static void testCopyAndMove() {
    Vector a{1.0, 2.0, 3.0};

    Vector copy(a);
    CHECK(copy == a);
    CHECK(copy.begin() != a.begin());  // deep copy, not shared storage

    Vector assigned(1);
    assigned = a;
    CHECK(assigned == a);

    Vector& self = assigned;
    assigned = self;                   // self-assignment is safe
    CHECK(assigned == a);

    Vector moved(std::move(copy));
    CHECK(moved == a);
    CHECK(copy.size() == 0);           // moved-from object is empty

    Vector moveAssigned(2);
    moveAssigned = std::move(moved);
    CHECK(moveAssigned == a);
    CHECK(moved.size() == 0);

    Vector x{1.0}, y{2.0, 3.0};
    swap(x, y);
    CHECK(x.size() == 2 && y.size() == 1);
    CHECK((x == Vector{2.0, 3.0}) && (y == Vector{1.0}));
}

static void testArithmetic() {
    Vector a{1.0, 2.0, 3.0};
    Vector b{4.0, 5.0, 6.0};

    CHECK((a + b) == (Vector{5.0, 7.0, 9.0}));
    CHECK((b - a) == (Vector{3.0, 3.0, 3.0}));
    CHECK((a * b) == (Vector{4.0, 10.0, 18.0}));

    Vector c(a);
    c += b;
    CHECK(c == (Vector{5.0, 7.0, 9.0}));
    c -= b;
    CHECK(c == a);
    c *= b;
    CHECK(c == (Vector{4.0, 10.0, 18.0}));

    CHECK(a != b);
    CHECK(a != (Vector{1.0, 2.0}));    // different size

    CHECK(a.dot(b) == 32.0);
    CHECK(Vector(0).dot(Vector(0)) == 0.0);
}

static void testStreams() {
    Vector a{1.5, -2.0, 3.25};
    std::ostringstream out;
    out << a;
    CHECK(out.str() == "1.5 -2 3.25");

    Vector b(3);
    std::istringstream in("7 8 9");
    in >> b;
    CHECK(b == (Vector{7.0, 8.0, 9.0}));

    Vector c(3);
    std::istringstream bad("1 two 3");
    bool threw = false;
    try {
        bad >> c;
    } catch (const std::runtime_error&) {
        threw = true;
    }
    CHECK(threw);
}

static void testRangeFor() {
    Vector v{1.0, 2.0, 3.0};
    for (double& e : v) e *= 2.0;
    double sum = 0.0;
    for (double e : v) sum += e;
    CHECK(sum == 12.0);
}

int main() {
    testConstruction();
    testCopyAndMove();
    testArithmetic();
    testStreams();
    testRangeFor();

    std::cout << (checks - failures) << "/" << checks << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
