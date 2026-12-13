# Thread handle lifetime in C++ and Rust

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

## Rust drops the handle during unwinding

In [thread_lifetime.rs](rust/thread_lifetime.rs), `main()` calls `panic::catch_unwind(program)` on the main thread. Inside `program()`, `thread::spawn(task1)` starts the worker and returns its `JoinHandle`, stored in `t1`.

1. `data[4]` panics on the main thread. The default panic hook prints the bounds error, and execution skips `t1.join()` and both prints around it. [Rust Book on panic and unwinding](https://doc.rust-lang.org/book/ch09-01-unrecoverable-errors-with-panic.html#unwinding-the-stack-or-aborting-in-response-to-a-panic)
2. Unwinding out of `program()` drops its local `t1`. This is the same point at which C++ `program()` destroys its local thread handle. Dropping Rust's `JoinHandle` detaches the worker, which can keep running independently. The same detach rule applies on a normal scope exit. [Rust `JoinHandle` documentation](https://doc.rust-lang.org/std/thread/struct.JoinHandle.html)
3. `catch_unwind` returns `Err` to `main()`, which prints `caught panic: true` and `main is still running.` The worker's print can appear at different points, depending on scheduling. [Rust `catch_unwind` documentation](https://doc.rust-lang.org/std/panic/fn.catch_unwind.html)

## Run the examples

From the repository root, run:

```sh
./run thread-lifetime
```

The C++ `main()` calls `program()`, which aborts before printing `Some error occurred!`. Switch the call to `good_program()` to see the handler print before the abort.

The worker's `Task 1 is running.` line depends on scheduling. The harness runs the example in a child process and reports `process aborted as expected` when the demonstration succeeds.

The harness then builds and runs Rust. Look for `caught panic: true` and `main is still running.` after the panic diagnostic. To see both join messages, change `data[4]` to `data[2]` in the Rust example and rerun. On that path, the worker is joined and `main()` prints `caught panic: false`.
