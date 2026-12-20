#include <iostream>
#include <thread>
#include <vector>
#include <exception>
using std::cout; using std::endl;

void task1() {
    cout << "Task 1 is running." << endl;
}

void program() {
    try {
        std::thread t1(task1); // t1 belongs to the try block.
        std::vector<int> data{0,1,2};
        static_cast<void>(data.at(4)); // Throws std::out_of_range.
        t1.join(); // The throw skips this call.
    } catch (std::exception &ex) {
        // This handler matches the exception. Before its body can run, stack
        // unwinding destroys data and then t1. The thread is still joinable
        // even if task1 has finished, so ~thread() calls std::terminate().
        cout << "Some error occurred!" << endl;
    }
}

void good_program() {
    std::thread t1(task1); // t1 belongs to the function's outer scope.
    try {
        std::vector<int> data{0,1,2};
        static_cast<void>(data.at(4)); // Throws std::out_of_range.
        t1.join(); // The throw skips this call here too.
    } catch (std::exception &ex) {
        // Unwinding destroys data. The outer t1 is still alive, so this
        // handler runs and can access it.
        cout << "Some error occurred!" << endl;
    }
    // At function exit, ~thread() still calls std::terminate().
    // Moving the join here would cover both the normal and handled-error paths.
}

int main() {
    try {
        program();
        // good_program();
    } catch (...) {
        // std::terminate() ends the process without entering this handler.
        cout << "An error occurred" << endl;
    }
}
