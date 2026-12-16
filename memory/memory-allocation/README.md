# C++ allocation benchmark

From the repository root, run `./run memory-allocation` with Clang or GCC.
The [program](cpp/allocation.cpp) times three million iterations of ordinary
`new` and `delete`, then placement `new` and explicit destruction in a reusable
aligned buffer. It prints the average time per iteration.

An empty compiler-specific assembly statement keeps each object address visible
to the compiler. This helps retain the allocation operations when building with
`-O3`. The benchmark uses a tiny object and one object is live at a time. Results
vary with the compiler, allocator, and machine.

One run on arm64 macOS with Apple Clang 21.0.0 and `-O3` produced:

```text
3000000 iterations
new/delete:    15.91 ns/iteration
placement new: 0.38 ns/iteration
```

Each value is the average of one timed loop. The result includes object
initialization and loop overhead, and the two loops run in a fixed order.
