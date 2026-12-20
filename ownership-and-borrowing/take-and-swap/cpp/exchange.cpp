#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

void swap_demo() {
    // Vectors make the allocation transfer visible: their element pointers
    // remain valid and follow the elements when the vectors are swapped.
    std::vector<int> a{1, 2};
    std::vector<int> b{3, 4};
    int* a_before = a.data();
    int* b_before = b.data();

    std::cout << "Before swap: a = [" << a[0] << ", " << a[1] << "] @ "
              << static_cast<void*>(a.data()) << ", b = [" << b[0] << ", "
              << b[1] << "] @ " << static_cast<void*>(b.data()) << '\n';
    std::swap(a, b);
    std::cout << "After swap:  a = [" << a[0] << ", " << a[1] << "] @ "
              << static_cast<void*>(a.data()) << ", b = [" << b[0] << ", "
              << b[1] << "] @ " << static_cast<void*>(b.data()) << '\n';
    assert(a.data() == b_before);
    assert(b.data() == a_before);
}

void take_demo() {
    std::vector<int> old_v{1, 2};

    // Save a pointer to the first element, not to the vector object itself.
    int* before = old_v.data();
    std::cout << "Before exchange: old_v = [" << old_v[0] << ", " << old_v[1]
              << "], first element = " << static_cast<void*>(before) << '\n';

    // Move the original vector into new_v and replace old_v with an empty one.
    auto new_v = std::exchange(old_v, std::vector<int>{});
    int* after = new_v.data();
    std::cout << "After exchange:  new_v = [" << new_v[0] << ", " << new_v[1]
              << "], first element = " << static_cast<void*>(after) << '\n';
    std::cout << "After exchange:  old_v is empty = " << std::boolalpha
              << old_v.empty() << '\n';

    assert(before == after);
    assert(old_v.empty());

    // The pointer remains valid while new_v owns the unchanged allocation.
    *before = 99;
    std::cout << "After writing through before: new_v = [" << new_v[0] << ", "
              << new_v[1] << "]\n";
    assert(new_v[0] == 99);
}

void replace_demo() {
    std::vector<int> old_v{1, 2};
    int* before = old_v.data();
    std::cout << "Before replace: old_v = [" << old_v[0] << ", " << old_v[1]
              << "], first element = " << static_cast<void*>(before) << '\n';

    // exchange returns the old vector and puts the chosen replacement in old_v.
    auto new_v = std::exchange(old_v, std::vector<int>{3, 4});
    std::cout << "After replace:  new_v = [" << new_v[0] << ", " << new_v[1]
              << "], first element = " << static_cast<void*>(new_v.data()) << '\n';
    std::cout << "After replace:  old_v = [" << old_v[0] << ", " << old_v[1]
              << "]\n";
    // The original vector's allocation is now owned by new_v.
    assert(before == new_v.data());
}

int main() {
    std::cout << "--- swap ---\n";
    swap_demo();
    std::cout << "\n--- take (exchange with an empty vector) ---\n";
    take_demo();
    std::cout << "\n--- replace (exchange with a chosen vector) ---\n";
    replace_demo();
}
