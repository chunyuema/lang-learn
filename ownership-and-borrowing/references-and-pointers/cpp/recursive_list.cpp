#include <iostream>
#include <memory>

// The pointer refers to a node; it does not own it or keep it alive.
struct RawNode {
    int value;
    const RawNode* next;
};

void raw_pointer_list() {
    RawNode second{2, nullptr};
    RawNode first{1, &second};
    const RawNode* current = &first;

    std::cout << "Raw pointers (local nodes):";
    while (current != nullptr) {
        std::cout << ' ' << current->value;
        current = current->next;
    }
    std::cout << '\n';
}

// Each unique_ptr owns the next node; nullptr marks the end of the list.
struct OwnedNode {
    int value;
    std::unique_ptr<OwnedNode> next;
};

void owned_pointer_list() {
    OwnedNode first{1, std::make_unique<OwnedNode>(OwnedNode{2, nullptr})};
    const OwnedNode* current = &first; // A non-owning pointer for traversal.

    std::cout << "unique_ptr (owned next node):";
    while (current != nullptr) {
        std::cout << ' ' << current->value;
        current = current->next.get();
    }
    std::cout << '\n';
    // Destroying first also destroys its unique_ptr and the node it owns.
}

int main() {
    raw_pointer_list();
    owned_pointer_list();
}
