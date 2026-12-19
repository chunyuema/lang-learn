# Language Learning by Comparison

Small, runnable programs for learning how programming languages express the same ideas differently. Examples are organized by **concept first** so implementations can be compared side by side.

## Quick start

List the available examples:

```sh
./run list
```

Run one example or every example:

```sh
./run error-hierarchies
./run all
```

These commands show the programs' actual output so you can compare it directly with the source and validate the demonstrated behavior.

Rust examples use Cargo. From the directory containing an example’s `Cargo.toml`, use `cargo run` for a single executable or `cargo run --bin <name>` when the manifest lists several. C++ examples are built directly with the C++ compiler.

The topic runners use temporary build directories where practical. Cargo’s default `target/` directory is ignored by Git.

## Repository layout

```text
.
├── harness.sh                  # Shared output and process-control helpers
├── run                         # Repository-level example dispatcher
├── memory/
│   └── memory-allocation/      # C++ allocation and object lifetime
├── ownership-and-borrowing/
│   └── self-address/           # Moving and borrowing `self` in Rust
└── examples/
    ├── error-hierarchies/      # C++ exceptions/expected vs Rust Result/panic
    │   ├── cpp/
    │   └── rust/
    ├── noexcept-moves/         # Move behavior and non-unwinding boundaries
    │   ├── cpp/
    │   └── rust/
    ├── thread-lifetime/
    │   └── cpp/                # Joinable thread destruction
    └── thread-errors/
        ├── cpp/                # exception_ptr and uncaught exceptions
        └── rust/               # join Results, panic payloads, and channels
```

Each topic owns its sources, compilation flags, concept-specific checks, and a small `run.sh`. Topic runners source `harness.sh` for labeled output, temporary build directories, and expected-abort handling. Cross-language examples live in sibling language directories within the same topic.

## Examples

### Macro practice

Run `./run macro` for the [Rust macro examples](examples/macro/rust/README.md). Add `--input` to try parsing a floating-point number.

### Error hierarchies

The [Notion notes](https://springbound.notion.site/Error-hierarchies-exceptions-vs-nested-enums-413e5d67dda680928e80e372f34c7a98) compare how C++ and Rust preserve error details as a failure moves through a program.

| Source | What it demonstrates |
| --- | --- |
| `examples/error-hierarchies/cpp/exceptions.cpp` | Handler order, slicing when catching by value, and `throw;` versus `throw e;`. |
| `examples/error-hierarchies/cpp/expected.cpp` | Manual propagation with `std::expected` and nested `std::variant` types. |
| `examples/error-hierarchies/rust/result.rs` | Nested errors, exhaustive matching, and propagation through `?` and `From`. |
| `examples/error-hierarchies/rust/panic.rs` | Catching an unwinding panic and inspecting its payload. |

This example requires Clang with C++23 `<expected>` support and Cargo. The fetches are simulated. Run `./run error-hierarchies` to see the successful programs side by side.

### Ownership and borrowing

Run `./run ownership-self-address` to print stack and heap addresses before and after borrowing or moving a Rust value. Exact addresses vary on every run; compare the relationships between them. The source is in [ownership-and-borrowing/self-address](ownership-and-borrowing/self-address/).

Run `./run partial-move` to compare moving struct fields and matching an `Option<String>` by value, shared reference, and mutable reference. The source is in [ownership-and-borrowing/partial-move](ownership-and-borrowing/partial-move/).

### Thread lifetime

The C++ example demonstrates why destroying a joinable `std::thread` calls `std::terminate`, including when another exception is already unwinding the stack. Its abnormal exit is intentional and counted as a successful observation by the harness.

### Errors across threads

The [Notion notes](https://app.notion.com/p/414e5d67dda680b8b0e9f694903e6ff9) compare how worker failures reach—or fail to reach—the joining thread. Run `./run thread-errors` to see all of these paths:

| Source | What it demonstrates |
| --- | --- |
| `cpp/uncaught.cpp` | An exception escaping a worker terminates the process; a catch around `join()` cannot see it. |
| `cpp/exception-ptr.cpp` | The worker catches and stores an exception, then main rethrows it after joining. |
| `cpp/multiple-workers.cpp` | One pre-sized exception slot per worker preserves dynamic exception types without a mutex. |
| `rust/panic_join.rs` | `join()` returns a panic payload that the joining thread can inspect. |
| `rust/result_join.rs` | Expected errors and panics form a nested `Result<Result<_, _>, _>`. |
| `rust/channel_loss.rs` | A panic before `send` produces no channel message; retaining and joining handles detects it. |

The harness checks the intentional C++ abnormal exit and keeps panic diagnostics visible. It does not execute undefined behavior such as rethrowing an empty `std::exception_ptr`.

### Noexcept and moves

Run `./run noexcept-moves` with a C++17 compiler and Cargo. Three C++ programs compare copying, `noexcept` moving, and move-only types during vector growth; another prints inferred move traits. The Rust programs show `Vec` growth, moving and cloning a `String`, and a failed `try_reserve` that preserves the vector. The harness also contrasts the C++ `noexcept` and Rust `extern "C"` boundaries while containing their intentional aborts. [Notion notes](https://app.notion.com/p/415e5d67dda6804ca844c25ee2087d9e)

### Memory allocation

Run `./run memory-allocation` to time ordinary `new`/`delete` and placement
`new` in an aligned byte buffer.
[Example walkthrough](memory/memory-allocation/README.md)

## Adding an example

1. Keep all files for a concept together. For a root-level theme such as `memory/`, use `<theme>/<concept>/<language>/`. Existing examples also use `examples/<concept>/<language>/`.
2. Add a small `run.sh` that sources `harness.sh`. Give Rust executables a `Cargo.toml` and use `harness_build_rust` when the runner needs to execute the binaries itself. Keep C++ compilation and concept-specific checks in the topic script.
3. Register a stable ID in the root `run` script and document the concept here.

Prefer examples that are focused, deterministic where possible, and explicit about whether compilation or runtime failure is intentional.
