#include <iostream>

void reference() {
    int x = 5;
    const int &y = x; // Read through y; x can still be changed directly.

    std::cout << "Reference before changing x: x = " << x << ", y = " << y
              << '\n';
    x = 6;
    std::cout << "Reference after changing x: x = " << x << ", y = " << y
              << '\n';
}

void reference_comparison() {
    int x = 5;
    int y = 5;
    int &ref_x = x; // Reference to x
    int &ref_y = y; // Reference to y
    std::cout << std::boolalpha << "  Equal values: " << (ref_x == ref_y)
              << "\n  Same object:  " << (&ref_x == &ref_y) << '\n';
}

void reassign_reference() {
    int x = 5;
    int &y = x; // Read through y; x can still be changed directly.
    std::cout << "Reference before changing x: x = " << x << ", y = " << y
              << '\n';

    // Taking the address of y gives the address of the object it refers to.
    std::cout << "Before assignment: &x = " << &x << ", &y = " << &y << '\n';

    // Changing x directly is allowed.
    x = 6;
    std::cout << "Reference after changing x: x = " << x << ", y = " << y
              << '\n';

    // Changing x through y is allowed.
    y = 7;
    std::cout << "Reference after changing y: x = " << x << ", y = " << y
              << '\n';

    // Assignment through y changes x; it does not make y refer to z.
    int z = 77;
    y = z;
    std::cout << "Reference after changing y: x = " << x << ", y = " << y
              << ", z = " << z << '\n';
    std::cout << "After assignment:  &x = " << &x << ", &y = " << &y
              << ", &z = " << &z << '\n';
}

struct Data {
    int value;
};

void assign_object_through_reference() {
    Data x{5};
    Data &y = x;
    Data z{77};

    std::cout << "  Before: x.value = " << x.value << " @ " << &x
              << "\n          y.value = " << y.value << " @ " << &y
              << "\n          z.value = " << z.value << " @ " << &z << '\n';

    // Copy z's value into x; y remains a reference to x.
    y = z;

    std::cout << "  After:  x.value = " << x.value << " @ " << &x
              << "\n          y.value = " << y.value << " @ " << &y
              << "\n          z.value = " << z.value << " @ " << &z << '\n';
}

void raw_pointer() {
    int x = 5;
    const int *y = &x; // Non-owning pointer to x; it may also be nullptr.

    x = 6;
    // x is still alive, so dereferencing y is valid.
    std::cout << "Raw pointer after changing x: x = " << x << ", *y = " << *y
              << '\n';
}

int main() {
    std::cout << "[Reference and borrowing]\n";
    reference();
    std::cout << "[Reference comparison]\n";
    reference_comparison();
    std::cout << "[Reference assignment]\n";
    reassign_reference();
    std::cout << "[Object reference assignment]\n";
    assign_object_through_reference();
    std::cout << "[Raw pointer]\n";
    raw_pointer();
}
