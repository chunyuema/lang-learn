# References and pointers

The examples compare Rust and C++ references and raw pointers to local values,
then use raw and owning pointers in recursive lists. The reference and raw
pointer examples are together for comparison; the lists are separate:

| Example | Rust | C++ |
| --- | --- | --- |
| References and raw pointers | [references_and_pointers.rs](rust/src/bin/references_and_pointers.rs) | [references_and_pointers.cpp](cpp/references_and_pointers.cpp) |
| Recursive list | [recursive_list.rs](rust/src/bin/recursive_list.rs) | [recursive_list.cpp](cpp/recursive_list.cpp) |

## A reference and a raw pointer to a local value

The Rust reference example creates `y: &i32` from `x`. Rust checks the shared borrow:
assigning to `x` before the last use of `y` is rejected. The commented-out
assignment shows where that error would occur. After `y`'s last use, the borrow
ends and `x` can be changed. Reading `*y` needs no `unsafe`.

The Rust raw pointer example creates `y: *const i32` with `std::ptr::addr_of!(x)`. Changing `x` while
holding the pointer is allowed. Reading `*y` requires `unsafe`; here `x` is
still alive and the access is valid. A raw pointer does not keep its target
alive, and `unsafe` does not make an invalid pointer valid.

The C++ reference example uses `const int& y = x` and changes `x` while `y`
still refers to it. Unlike Rust's shared borrow, the C++ reference does not
prevent that assignment. The C++ pointer example reads `*y` without an
`unsafe` block. Both are non-owning and require the target to remain alive.
A C++ reference is accessed as `y` and cannot be reseated; a pointer is
accessed as `*y`, can be reassigned, and can be null. `const` prevents writing
through these particular reference and pointer types; it does not make `x`
immutable through other access paths.

## Recursive lists

The Rust and C++ examples each
build the same two-node list in two ways. A node cannot contain another node
of its own type directly: its size would depend on itself. A pointer has a
known size, so each node has a finite size even when a list can grow.

## Raw pointers: referring without owning

`first` and `second` are separate local nodes. `first.next` points to `second`;
a null pointer marks the end. Both nodes stay alive and in place while the
example traverses them. The pointer does not own the next node or extend its
lifetime. Returning or using a pointer after its node has gone away would make
access invalid in either language.

Rust allows raw pointers in safe code, but dereferencing one requires `unsafe`.
The code explains why its dereference is valid. C++ permits dereferencing a
raw pointer without an `unsafe` block; the programmer must still ensure it is
valid. Rust's safe references are a separate alternative: their lifetimes are
checked by the borrow checker.

## Owning the next node

Rust's `Option<Box<OwnedNode>>` owns the next node when it is `Some`; `None`
marks the end. The `Box` allocates that node separately. In C++, the analogous
exclusive owner is `std::unique_ptr<OwnedNode>`; its empty state is `nullptr`.
The first node is local in both examples. When it goes out of scope, its owning
pointer releases the next node, which in turn releases any node it owns.
During traversal, Rust borrows nodes with `as_deref()` and C++ uses a
non-owning pointer from `get()`; neither traversal takes ownership.

This is analogous to `Cons(i32, Box<List>)` from the Rust book, though these
examples use structs and an optional next link instead of an enum with `Cons`
and `Nil` variants. `Box` and `unique_ptr` solve the fixed-size problem and
express ownership; they don't set a fixed maximum list length.

## Run

From the `lang-learn` repository root:

```sh
./run references-and-pointers
```
