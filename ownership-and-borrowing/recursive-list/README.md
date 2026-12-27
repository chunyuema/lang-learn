# Recursive lists: raw pointers and ownership

The [Rust](rust/src/main.rs) and [C++](cpp/recursive_list.cpp) examples each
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
./run recursive-list
```
