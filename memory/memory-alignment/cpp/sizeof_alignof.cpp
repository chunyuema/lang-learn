#include <cstdint>
#include <iostream>
#include <typeinfo>

// Data inherits its alignment requirement from its double array.
struct Data {
    double values[8];
};

struct alignas(32) AlignedData32 {
    double values[8];
};

struct alignas(64) AlignedData64 {
    double values[8];
};

// This machine reports 128-byte cache lines. Objects of this type start on a
// 128-byte boundary. Here values occupies 64 bytes and the remaining 64 bytes
// are padding, so consecutive array elements each start on such a boundary.
struct alignas(128) AlignedData128 {
    double values[8];
};

template <typename T>
void inspect(const T& obj) {
    auto addr = reinterpret_cast<std::uintptr_t>(&obj);
    std::cout << "size: " << sizeof(T) << " bytes\n";
    std::cout << "alignment of double: " << alignof(double) << "\n";
    std::cout << "alignment of " << typeid(T).name() << ": "<<  alignof(T) << "\n";
    std::cout << "address: " << addr << "\n";
    // A 32-byte-aligned address can have remainder 0 or 32 modulo 64.
    std::cout << "address % 32: " << addr % 32 << "\n";
    std::cout << "address % 64: " << addr % 64 << "\n";
    std::cout << "address % 128: " << addr % 128 << "\n";
}

int main() {
    std::cout << "---- unaligned ----\n";
    Data a{};
    inspect(a);

    std::cout << "---- aligned to 32 bytes ----\n";
    AlignedData32 c{};
    inspect(c);

    std::cout << "---- aligned to 64 bytes ----\n";
    AlignedData64 b{};
    inspect(b);

    std::cout << "---- aligned to 128 bytes ----\n";
    AlignedData128 d{};
    inspect(d);
}
