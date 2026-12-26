#include <iostream>
#include <memory>
#include <vector>

struct Pool {
    std::vector<int> available{1, 2};

    void release(int value) {
        available.push_back(value);
        std::cout << "  Returned " << value << "; pool size: "
                  << available.size() << '\n';
    }

    ~Pool() { std::cout << "  Destroying pool and its vector\n"; }
};

struct Handle {
    Pool* pool = nullptr; // Non-owning: the pool must outlive this handle.
    int value = 42;

    ~Handle() {
        std::cout << "  Destroying handle\n";
        std::cout << "  Returning value to pool\n";
        pool->release(value);
    }
};

struct BadService {
    Handle handle; // Destroyed second.
    Pool pool;     // Destroyed first.

    BadService() { handle.pool = &pool; }
};

struct GoodService {
    Pool pool;     // Destroyed second.
    Handle handle; // Destroyed first, while pool is still alive.

    GoodService() { handle.pool = &pool; }
};

struct Handle2 {
    std::shared_ptr<Pool> pool; // Shares ownership of the pool.
    int value = 42;

    ~Handle2() {
        std::cout << "  Destroying handle\n";
        // The pointer can be empty if Service construction fails.
        if (pool) {
            std::cout << "  Returning value to pool\n";
            pool->release(value);
        }
    }
};

struct Service {
    Handle2 handle;             // Destroyed second.
    std::shared_ptr<Pool> pool; // Destroyed first; handle.pool still owns it.

    Service() {
        pool = std::make_shared<Pool>();
        handle.pool = pool;
    }
};

int main() {
    std::cout << std::unitbuf;
    {
        std::cout << "Good order: handle returns its value first\n";
        GoodService service;
        std::cout << "  Both members are alive\n";
    }

    {
        std::cout << "\nUsing a shared pointer\n";
        Service service;
        std::cout << "  Both shared pointers own the pool\n";
    }

    {
        std::cout << "\nBad order: pool is destroyed before handle (undefined behavior)\n";
        BadService service;
        std::cout << "  Both members are alive\n";
        std::cout << "  Service address: " << &service << ", pool address: " << &service.pool
                  << ", vector address: " << &service.pool.available << '\n';
        // The vector object's storage remains within the service, but the
        // Pool and vector lifetimes end before the handle calls release().
        // The vector's separate element storage has already been released.
        // Using the destroyed vector is undefined behavior: it may appear to
        // work, crash, corrupt memory (including reused storage), or leak an
        // allocation. None of these outcomes is guaranteed. A printed size
        // of 1 does not prove that the destructor set the size to 0, or that
        // a live vector containing 42 exists afterward.
    }
}
