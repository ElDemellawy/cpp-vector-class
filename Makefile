CXX      ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -O2
CPPFLAGS  = -Iinclude

.PHONY: all test sanitize clean

all: build/test_vector

build/test_vector: src/Vector.cpp tests/test_vector.cpp include/Vector.h
	@mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) src/Vector.cpp tests/test_vector.cpp -o $@

test: build/test_vector
	./build/test_vector

# Same tests under AddressSanitizer + UBSan (catches leaks, double frees, out-of-bounds)
sanitize:
	@mkdir -p build
	$(CXX) $(CPPFLAGS) -std=c++17 -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
		src/Vector.cpp tests/test_vector.cpp -o build/test_vector_san
	./build/test_vector_san

clean:
	rm -rf build
