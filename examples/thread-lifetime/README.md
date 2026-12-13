# When destroying a C++ thread handle aborts the process

In [thread-and-crash.cpp](cpp/thread-and-crash.cpp), the main thread starts a worker by constructing `std::thread t1(task1)`. The worker runs `task1()`. The object `t1` lives on the main thread's stack and is the handle the main thread uses to join or detach the worker. Even after the worker finishes, that handle stays joinable until it is joined or detached.

Both functions call `data.at(4)` on a vector with three elements. The resulting `std::out_of_range` skips the following `t1.join()`. The scope of `t1` determines when its destructor runs.

## `program()` destroys `t1` before the handler

1. The main thread constructs `t1` inside the `try` block.
2. `data.at(4)` throws. Before the matching `catch` body can run, the main thread unwinds the stack, destroying `data` and then `t1` in reverse order of construction.
3. The destructor finds that `t1` is still joinable and calls `std::terminate()`. The process aborts before the handler can print anything.

## `good_program()` destroys `t1` after the handler

1. The main thread constructs `t1` in the function scope, outside the `try` block.
2. `data.at(4)` throws. Unwinding destroys `data`, while `t1` stays alive. The handler runs and prints `Some error occurred!`.
3. At the function's closing brace, the main thread destroys the still-joinable `t1`. The process aborts before control returns to `main()`.

For this example, moving the join in `good_program()` to just after the `catch` lets both normal execution and the handled exception reach it.

## Why the whole process aborts

The main thread runs the destructor, which calls `std::terminate()`. The example never installs a different handler with `std::set_terminate()`, so the default terminate handler calls `std::abort()`. That ends the process, including the main thread and the worker if it is still running. The outer `catch (...)` in `main()` handles thrown exceptions, and this abort happens through a function call. [Sandor Dargo, *The Many Ways to End a C++ Program*](https://www.sandordargo.com/blog/2026/11/18/ways-to-end-a-cpp-program#stdabort)

C++ requires an explicit choice for a joinable `std::thread` because both automatic behaviors have risks. Automatically joining can hang if the worker is waiting for a signal that the main thread would send in the handler. Automatically detaching can leave the worker using references to local objects that unwinding has already destroyed. [C++ committee discussion](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2016/p0206r0.html)

## Run the example

From the repository root, run:

```sh
./run thread-lifetime
```

With `main()` calling `good_program()`, look for `Some error occurred!` before the abort. To observe the earlier abort, switch the call in `main()` to `program()` and run the same command. The runner's heading describes the `program()` case in both runs, so use the presence or absence of the handler message to tell the cases apart.

The worker's `Task 1 is running.` line depends on scheduling. The harness runs the example in a child process and reports `process aborted as expected` when the demonstration succeeds.
