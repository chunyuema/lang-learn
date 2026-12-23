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

| Service | Declaration order | Destruction order |
| --- | --- | --- |
| `GoodService` | `pool`, then `handle` | `handle`, then `pool` |
| `BadService` | `handle`, then `pool` | `pool`, then `handle` |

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

## Run the example

From the `lang-learn` repository root:

```sh
./run member-destruction-order
```

The good and shared-pointer cases run first. The runner executes the program
in a separate process because the bad case intentionally has undefined
behavior; its output and exit status can vary between runs and builds.
