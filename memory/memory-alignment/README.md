# Memory alignment in C++

From the repository root, run:

```sh
./run memory-alignment
```

The runner builds and runs [sizeof_alignof.cpp](cpp/sizeof_alignof.cpp) and
the [Rust example](rust/src/main.rs). Both compare four structures containing
eight floating-point values, with natural, 32-, 64-, and 128-byte alignment.
It also runs [tail_padding.cpp](cpp/tail_padding.cpp), which compares member
order and packing for structures containing a `double` and a `char`.

## Size and alignment

`sizeof(T)` gives the storage size of an object in bytes. `alignof(T)` gives
its alignment requirement: an object's address must be a multiple of that
value. Alignment constrains the address; it does not select an exact address.

On the Apple M3 Pro used for this example, `double` has size and alignment 8,
so the array occupies 64 bytes. A run produced these type properties:

| Type | Alignment | Size |
| --- | ---: | ---: |
| `Data` | 8 | 64 |
| `AlignedData32` | 32 | 64 |
| `AlignedData64` | 64 | 64 |
| `AlignedData128` | 128 | 128 |

`Data` has the alignment required by its `double` array; it is naturally
aligned, even though the program labels it “unaligned”. The other declarations
use `alignas` to request stronger alignment. These sizes and the natural
alignment are observations on this system; support for extended alignments
and type properties can differ between implementations.

## Reading the addresses

The program prints each address modulo 32, 64, and 128. A zero remainder
means the address is a multiple of that number. For example, an object with
32-byte alignment must have `address % 32 == 0`, but its remainder modulo 64
can be either 0 or 32. It may happen to be aligned more strongly than required.
Addresses and incidental alignment can change between runs or builds.

## Padding and arrays

On this machine, `AlignedData128::values` occupies 64 bytes, but the whole
object occupies 128 bytes. The remaining 64 bytes are padding. An object's
size must allow consecutive elements in an array to meet the type's alignment:

```text
AlignedData128 items[2]
| values: 64 bytes | padding: 64 bytes | values: 64 bytes | padding: 64 bytes |
^ 128-byte boundary                    ^ 128-byte boundary
```

The padding is part of the object, not additional elements of `values`.

## Member order and packed structures

In `tail_padding.cpp`, each of four arrays contains three objects. The program
prints each type's size, alignment and member offsets, followed by the member
addresses in hexadecimal and decimal. The output sections follow the same
order as the calls in `main`:

| Type | Member order | Size | Alignment | Offset of `x` | Offset of `y` |
| --- | --- | ---: | ---: | ---: | ---: |
| `Data` | `double x`, `char y` | 16 | 8 | 0 | 8 |
| `DataReordered` | `char y`, `double x` | 16 | 8 | 8 | 0 |
| `DataPacked` | `double x`, `char y` | 9 | 1 | 0 | 8 |
| `DataPackedReordered` | `char y`, `double x` | 9 | 1 | 1 | 0 |

These values are from a run on this machine; layout and alignment depend on
the implementation. Here, `double` occupies 8 bytes and `char` occupies 1.
The ordinary structures each have 7 padding bytes, but in different places:

```text
Data:          | x: 8 bytes | y: 1 byte | tail padding: 7 bytes |
DataReordered: | y: 1 byte  | padding: 7 bytes | x: 8 bytes    |
```

In an array, consecutive elements start `sizeof(T)` bytes apart: 16 bytes
for these two types. The tail padding in `Data` ensures the next element is
properly aligned; in `DataReordered`, padding before `x` aligns that member.

The packed types use `__attribute__((packed))`, a compiler extension rather
than standard C++. In this run they have no padding and array elements start
9 bytes apart. Consequently, a packed `x` can be at an address that is not
divisible by 8. Packing saves space here, but unaligned access behavior and
cost depend on the compiler and machine. The program calculates member
addresses from the enclosing object's address and member offsets; it does not
read through a potentially misaligned `double*`.

## Cache lines

`sysctl hw.cachelinesize` reports 128 bytes on the Apple M3 Pro used here.
That is a property of this machine, not a C++ guarantee. Two 64-byte objects
can occupy the same 128-byte cache line, but their actual addresses determine
whether they do. An object can also span multiple lines.

On this machine, a 128-byte-aligned object starts at a 128-byte cache-line
boundary. Alignment alone does not establish a performance improvement; the
workload, access pattern, and additional padding matter too.
