use std::mem::{align_of, size_of};

struct Data {
    values: [f64; 8],
}

#[repr(align(32))]
struct AlignedData32 {
    values: [f64; 8],
}

#[repr(align(64))]
struct AlignedData64 {
    values: [f64; 8],
}

#[repr(align(128))]
struct AlignedData128 {
    values: [f64; 8],
}

fn inspect<T>(name: &str, value: &T) {
    let address = value as *const T as usize;

    println!("---- {name} ----");
    println!("size of f64: {} bytes", size_of::<f64>());
    println!(
        "size of {}: {} bytes",
        std::any::type_name::<T>(),
        size_of::<T>()
    );
    println!("alignment: {}", align_of::<T>());
    println!("address: {address}");
    println!("address % 32: {}", address % 32);
    println!("address % 64: {}", address % 64);
    println!("address % 128: {}", address % 128);
}

fn main() {
    let a = Data { values: [0.0; 8] };
    let b = AlignedData32 { values: [0.0; 8] };
    let c = AlignedData64 { values: [0.0; 8] };
    let d = AlignedData128 { values: [0.0; 8] };

    inspect("natural alignment", &a);
    inspect("aligned to 32 bytes", &b);
    inspect("aligned to 64 bytes", &c);
    inspect("aligned to 128 bytes", &d);
}
