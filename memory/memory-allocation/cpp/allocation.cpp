#include <chrono>
#include <cstddef>
#include <cstdio>
#include <new>

struct Data {
    char c;
    int i;
    double d;
};

int main() {
    constexpr int N = 3'000'000;
    using Clock = std::chrono::steady_clock;

    // Allocate storage and construct a Data object on each iteration.
    // delete destroys the object and releases its storage.
    auto start = Clock::now();
    for (int i = 0; i < N; ++i) {
        Data* obj = new Data{};
        // Make the pointer visible to the compiler so allocation is retained.
        asm volatile("" : : "r"(obj) : "memory");
        delete obj;
    }
    auto end = Clock::now();
    double regular_ns = std::chrono::duration<double, std::nano>(end - start).count() / N;

    // Reuse one suitably sized and aligned buffer for every Data object.
    // Placement new constructs in that buffer; the explicit destructor ends
    // the object's lifetime while the buffer remains available for reuse.
    alignas(Data) std::byte buffer[sizeof(Data)];
    start = Clock::now();
    for (int i = 0; i < N; ++i) {
        Data* obj = new (buffer) Data{};
        asm volatile("" : : "r"(obj) : "memory");
        obj->~Data();
    }
    end = Clock::now();
    double placement_ns = std::chrono::duration<double, std::nano>(end - start).count() / N;

    std::printf("%d iterations\n", N);
    std::printf("new/delete:    %.2f ns/iteration\n", regular_ns);
    std::printf("placement new: %.2f ns/iteration\n", placement_ns);
}
