use std::ptr;

fn reference() {
    let mut x = 5;
    let y: &i32 = &x;

    // x = 6; // Error: y is still used below, so its shared borrow is active.
    println!("Safe reference: x = {}, *y = {}", x, *y);
    println!("Safe reference: x = {}, y = {}", x, y); // Formatting follows y to its value.
    // The borrow ends after its last use, so x can be changed here.
    x = 6;
    println!("After the borrow ends: x = {}", x);
}

fn reference_comparison() {
    let x = 5;
    let y = 5;
    let ref_x: &i32 = &x;
    let ref_y: &i32 = &y;
    println!("  Equal values: {}", ref_x == ref_y);
    println!("  Same object:  {}", ptr::eq(ref_x, ref_y)); // Compares referent addresses.
}

fn reassign_reference() {
    let mut x = 5;
    let mut y: &i32 = &x;

    println!(
        "Before reassigning reference: x = {} @ {:p}, *y = {} @ {:p}",
        x, &x, *y, y
    );
    x = 6; // This is allowed because y is not used after this point.
    y = &x; // Reassign y to point to the new value of x.
    println!(
        "After reassigning reference: x = {} @ {:p}, *y = {} @ {:p}",
        x, &x, *y, y
    );

    let z = 7;
    y = &z; // Reassign y to point to z.
    println!(
        "After reassigning reference to z: z = {} @ {:p}, *y = {} @ {:p}",
        z, &z, *y, y
    );
}

struct Data {
    value: i32,
}

fn reassign_object_reference() {
    let x = Data { value: 5 };
    let mut y: &Data = &x;
    let z = Data { value: 77 };

    println!(
        "  Before: x.value = {} @ {:p}\n          y.value = {} @ {:p}\n          z.value = {} @ {:p}",
        x.value, &x, y.value, y, z.value, &z
    );

    y = &z; // Change the reference; x and z are unchanged.

    println!(
        "  After:  x.value = {} @ {:p}\n          y.value = {} @ {:p}\n          z.value = {} @ {:p}",
        x.value, &x, y.value, y, z.value, &z
    );
}

fn raw_pointer() {
    let mut x = 5;
    let y: *const i32 = ptr::addr_of!(x);

    // A raw pointer does not keep a shared borrow active like &i32 does.
    x = 6;
    // SAFETY: y points to the live, aligned x; no reference to x is in use.
    println!("Raw pointer after changing x: x = {}, *y = {}", x, unsafe {
        *y
    });
}

fn main() {
    println!("[Reference and borrowing]");
    reference();
    println!("[Reference comparison]");
    reference_comparison();
    println!("[Reference assignment]");
    reassign_reference();
    println!("[Object reference assignment]");
    reassign_object_reference();
    println!("[Raw pointer]");
    raw_pointer();
}
