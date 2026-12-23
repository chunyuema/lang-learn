# Member destruction order and object lifetime

The [C++ example](cpp/member_destruction_order.cpp) explores what happens when
one member refers to another during destruction. `GoodService` and `BadService`
contain a `Pool` and a `Handle`; the handle holds a non-owning pointer to the
pool and returns a value to its vector in its destructor. A third service
compares this with shared ownership.

## Declaration order determines destruction order

C++ initializes members in their declaration order and destroys them in the
reverse order, regardless of the order in a constructor's initializer list.
The service's destructor body runs before its members are destroyed. Both
service constructors in the example set `handle.pool = &pool` after their
members have been initialized; their difference is the member order.

| Service       | Declaration order     | Destruction order     |
| ------------- | --------------------- | --------------------- |
| `GoodService` | `pool`, then `handle` | `handle`, then `pool` |
| `BadService`  | `handle`, then `pool` | `pool`, then `handle` |

In `GoodService`, the handle returns `42` while the pool is still alive. The
vector starts with `{1, 2}`, so `release()` prints a size of `3`. After the
handle finishes, the pool is destroyed. The `Pool` destructor body runs before
its vector member is destroyed, so the vector is still alive in that body.

In `BadService`, the pool is destroyed first. Its vector is destroyed after
the `Pool` destructor body finishes. When the handle subsequently calls
`pool->release(42)`, it tries to use an object whose lifetime has ended. This
is **undefined behavior**.

## Shared ownership

`Service` uses `std::shared_ptr<Pool>` for both its pool member and the
`Handle2` member's pointer. Both share ownership of a separately allocated
pool. Like `BadService`, it declares the handle first, so the service's pool
pointer is destroyed first. That only releases one owner: `handle.pool` keeps
the pool alive while `Handle2` returns `42`. When the handle's shared pointer
is destroyed after its destructor body, the pool is destroyed if no owners
remain. The null check also handles an empty pointer if construction fails.

## Storage is not the same as an object's lifetime

In `BadService`, the `Pool` and its vector are stored within the service. Their
former storage remains within the service's storage during member destruction,
and the handle still holds a pointer value. Neither fact keeps the `Pool` or
vector alive or makes access through the pointer valid.

The vector's elements occupy separate dynamically allocated storage. The
vector destructor releases that storage. A later invalid operation may appear
to work, crash, corrupt memory, or leak an allocation; none of these outcomes
is guaranteed. A printed size such as `1` does not prove the destructor reset
the vector's size to zero, that a live vector now holds `42`, or that memory
was leaked.

## The same ownership relationship in safe Rust

The original C++ service owns both its embedded pool and its handle. The
handle's raw pointer does not own the pool; it refers to another member of
the same service. This makes the service self-referential.

```text
Service owns
├── Pool ◄───────────────────┐
└── Handle                   │
    └── reference ───────────┘
```

In Rust, a handle can borrow a pool without owning it. For example, the local
`pool` below owns the value and `handle` borrows it. But attempting to put
both in one service this way does not compile:

```rust,compile_fail
struct Pool {
    available: Vec<i32>,
}

struct Handle<'a> {
    pool: &'a mut Pool,
}

impl Drop for Handle<'_> {
    fn drop(&mut self) {
        self.pool.available.push(42);
    }
}

struct Service<'a> {
    pool: Pool,
    handle: Handle<'a>,
}

fn main() {
    let mut pool = Pool { available: vec![1, 2] };
    let handle = Handle { pool: &mut pool }; // Borrows the local pool.
    let _service = Service { pool, handle }; // Cannot move a borrowed pool.
}
```

Moving `pool` into the service transfers ownership and places the value in the
service's field. The handle's reference points to the pool's original location;
moving the pool while that borrow is still needed would invalidate it. Rust
therefore rejects this construction. Once the handle is dropped and the borrow
ends, the pool can be moved, but that handle is no longer available to put in
the service.

This construction is rejected before it can reproduce the C++ destruction
bug. Preventing use of a destroyed pool is also an intended guarantee of safe
Rust: a borrow used by a handle's destructor must remain valid through that
destructor. Rust drops struct fields in declaration order, unlike C++'s
reverse declaration order. Specialized self-referential designs are possible,
but must ensure both stable references and valid lifetimes.

The runnable [Rust example](rust/src/main.rs) uses `Rc<RefCell<Pool>>` in a
`Service` to share ownership: Rust drops
its `pool` field first, but the handle's `Rc` keeps the pool alive while the
handle returns its value. `RefCell` checks mutable borrowing at runtime.

## Run the example

From the `lang-learn` repository root:

```sh
./run member-destruction-order
```

The Rust example runs first, followed by the C++ good and shared-pointer cases.
The runner executes the C++ program in a separate process because its bad case intentionally has undefined
behavior; its output and exit status can vary between runs and builds.
