#include <cstdint>
#include <iostream>

struct Data {
  double x;
  char y;
};

struct DataReordered {
  char y;
  double x;
};

struct DataPacked {
  double x;
  char y;
} __attribute__((packed));

struct DataPackedReordered {
  char y;
  double x;
} __attribute__((packed));

template <typename T, size_t N> void print_alignment_info(const T (&data)[N]) {
  std::cout << "Size: " << sizeof(T) << "\n";
  std::cout << "Alignment: " << alignof(T) << "\n";
  std::cout << "Offset of x: " << offsetof(T, x) << "\n";
  std::cout << "Offset of y: " << offsetof(T, y) << "\n";
  for (size_t i = 0; i < N; ++i) {
    std::cout << "Element " << i << ":\n";
    // data[i] is one object; T is its struct type.
    auto ptr = reinterpret_cast<const char *>(&data[i]);
    auto x_ptr = ptr + offsetof(T, x);
    auto y_ptr = ptr + offsetof(T, y);
    std::cout << "Address of x: " << static_cast<const void *>(x_ptr) << " ("
              << reinterpret_cast<std::uintptr_t>(x_ptr) << ")\n";
    std::cout << "Address of y: " << static_cast<const void *>(y_ptr) << " ("
              << reinterpret_cast<std::uintptr_t>(y_ptr) << ")\n";
  }
  std::cout << "-----------------------------\n";
}

int main() {
  Data arr[3]{};
  DataReordered arr_reordered[3]{};
  DataPacked arr_packed[3]{};
  DataPackedReordered arr_packed_reordered[3]{};

  print_alignment_info(arr);
  print_alignment_info(arr_reordered);
  print_alignment_info(arr_packed);
  print_alignment_info(arr_packed_reordered);
}
