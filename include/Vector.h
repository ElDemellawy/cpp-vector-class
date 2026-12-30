#ifndef VECTOR_H
#define VECTOR_H

#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <numeric>
#include <stdexcept>

/**
 * Dense column vector of doubles with manual memory management.
 *
 * Implements the rule of five (copy/move construction and assignment),
 * element-wise arithmetic, equality, a dot product, stream I/O and
 * pointer-based iterators so it works with range-for and <algorithm>.
 */
class Vector {
public:
    explicit Vector(size_t rows);                 // zero-initialised
    Vector(size_t rows, double initValue);        // filled with initValue
    Vector(std::initializer_list<double> l);      // Vector v{1.0, 2.0, 3.0};

    ~Vector();
    Vector(const Vector& other);
    Vector(Vector&& other) noexcept;
    Vector& operator=(const Vector& other);
    Vector& operator=(Vector&& other) noexcept;

    friend void swap(Vector& a, Vector& b);

    bool operator==(const Vector& b) const;
    bool operator!=(const Vector& b) const;

    Vector& operator+=(const Vector& b);
    Vector  operator+(const Vector& b) const;
    Vector& operator-=(const Vector& b);
    Vector  operator-(const Vector& b) const;
    Vector& operator*=(const Vector& b);          // element-wise (Hadamard) product
    Vector  operator*(const Vector& b) const;     // element-wise (Hadamard) product

    double dot(const Vector& b) const;            // scalar product

    double*       begin();
    double*       end();
    const double* begin() const;
    const double* end() const;

    size_t size() const;

    friend std::ostream& operator<<(std::ostream& outputStream, const Vector& m);
    friend std::istream& operator>>(std::istream& inputStream, Vector& m);

private:
    size_t  rows_ = 0;
    double* data  = nullptr;
};

#endif // VECTOR_H
