#include "Vector.h"

Vector::Vector(size_t rows, double initValue) {
    rows_ = rows;
    if (rows_ > 0) {
        data = new double[rows_];
        for (size_t i = 0; i < rows_; ++i) {
            data[i] = initValue;
        }
    } else {
        data = nullptr;
    }
}

Vector::Vector(size_t rows) {
    rows_ = rows;
    if (rows_ > 0) {
        data = new double[rows_];
        for (size_t i = 0; i < rows_; ++i) {
            data[i] = 0.0;
        }
    } else {
        data = nullptr;
    }
}

Vector::Vector(std::initializer_list<double> l) {
    rows_ = l.size();
    if (rows_ > 0) {
        data = new double[rows_];
        size_t i = 0;
        for (double val : l) {
            data[i++] = val;
        }
    } else {
        data = nullptr;
    }
}

// destructor
Vector::~Vector() {
    delete[] data;
    data = nullptr;
    rows_ = 0;
}

// Copy constructor
Vector::Vector(const Vector& other) {
    rows_ = other.rows_;
    if (rows_ > 0) {
        data = new double[rows_];
        for (size_t i = 0; i < rows_; ++i) {
            data[i] = other.data[i];
        }
    } else {
        data = nullptr;
    }
}

// Move constructor
Vector::Vector(Vector&& other) noexcept {
    rows_ = other.rows_;
    data = other.data;
    other.rows_ = 0;
    other.data = nullptr;
}

// Copy assignment operator
Vector& Vector::operator=(const Vector& other) {
    if (this != &other) {
        delete[] data;
        rows_ = other.rows_;
        if (rows_ > 0) {
            data = new double[rows_];
            for (size_t i = 0; i < rows_; ++i) {
                data[i] = other.data[i];
            }
        } else {
            data = nullptr;
        }
    }
    return *this;
}

// Move assignment operator
Vector& Vector::operator=(Vector&& other) noexcept {
    if (this != &other) {
        delete[] data;
        rows_ = other.rows_;
        data = other.data;
        other.rows_ = 0;
        other.data = nullptr;
    }
    return *this;
}

void swap(Vector& a, Vector& b) {
    size_t temp_rows = a.rows_;
    double* temp_data = a.data;
    a.rows_ = b.rows_;
    a.data = b.data;
    b.rows_ = temp_rows;
    b.data = temp_data;
}

bool Vector::operator ==(const Vector& b) const {
    if (rows_ != b.rows_) {
        return false;
    }
    for (size_t i = 0; i < rows_; ++i) {
        if (data[i] != b.data[i]) {
            return false;
        }
    }
    return true;
}

bool Vector::operator !=(const Vector& b) const {
    return !(*this == b);
}

Vector& Vector::operator +=(const Vector& b) {
    assert(rows_ == b.rows_);
    for (size_t i = 0; i < rows_; ++i) {
        data[i] += b.data[i];
    }
    return *this;
}

Vector Vector::operator +(const Vector& b) const {
    assert(rows_ == b.rows_);
    Vector result(*this);
    result += b;
    return result;
}

Vector& Vector::operator -=(const Vector& b) {
    assert(rows_ == b.rows_);
    for (size_t i = 0; i < rows_; ++i) {
        data[i] -= b.data[i];
    }
    return *this;
}

Vector Vector::operator -(const Vector& b) const {
    assert(rows_ == b.rows_);
    Vector result(*this);
    result -= b;
    return result;
}

Vector Vector::operator *(const Vector& b) const {
    assert(rows_ == b.rows_);
    Vector result(rows_);
    for (size_t i = 0; i < rows_; ++i) {
        result.data[i] = data[i] * b.data[i];
    }
    return result;
}

Vector& Vector::operator *=(const Vector& b) {
    assert(rows_ == b.rows_);
    for (size_t i = 0; i < rows_; ++i) {
        data[i] *= b.data[i];
    }
    return *this;
}

// print matrixelements to stream
std::ostream& operator <<(std::ostream &outputStream, const Vector& m) {
    for (size_t i = 0; i < m.rows_; ++i) {
        if (i > 0) {
            outputStream << " ";
        }
        outputStream << m.data[i];
    }
    return outputStream;
}

// read matrixelements from stream
std::istream& operator >>(std::istream &inputStream, Vector& m) {
    for (size_t i = 0; i < m.rows_; ++i) {
        if (!(inputStream >> m.data[i])) {
            throw std::runtime_error("Error reading vector from stream");
        }
    }
    return inputStream;
}

double* Vector::begin() {
    return data;
}
double* Vector::end() {
    return data + rows_;
}
const double* Vector::begin() const {
    return data;
}
const double* Vector::end() const {
    return data + rows_;
}

size_t Vector::size() const {
    return rows_;
}

double Vector::dot(const Vector& b) const {
    assert(rows_ == b.rows_);
    if (rows_ == 0) {
        return 0.0;
    }
    double result = 0.0;
    size_t idx = 0;
    result = std::accumulate(data, data + rows_, 0.0,
        [&b, &idx](double sum, double val) {
            double product = val * b.data[idx++];
            return sum + product;
        });
    return result;
}