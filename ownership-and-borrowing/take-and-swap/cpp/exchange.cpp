#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

int main() {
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
