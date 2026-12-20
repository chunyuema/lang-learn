use std::{
    mem::{replace, swap, take},
    println,
};

fn main() {
    println!("--- swap ---");
    swap_demo();
    println!("\n--- take ---");
    take_demo();
    println!("\n--- replace ---");
    replace_demo();
}

fn swap_demo() {
    let mut s1 = "string 1".to_string();
    let mut s2 = "string 2".to_string();

    // as_ptr() points to the string bytes on the heap, not to the String
    // variable itself. {:p} formats that pointer as an address.
    println!(
        "Before swap: s1 = {s1} @ {:p}, s2 = {s2} @ {:p}",
        s1.as_ptr(),
        s2.as_ptr()
    );
    // Exchange the String values, including ownership of their allocations.
    // The bytes stay in place, so their addresses follow the values.
    swap(&mut s1, &mut s2);
    println!(
        "After swap:  s1 = {s1} @ {:p}, s2 = {s2} @ {:p}",
        s1.as_ptr(),
        s2.as_ptr()
    );
}

fn take_demo() {
    let mut old_v = vec![1, 2];

    // Save a mutable raw pointer to the first element before the move.
    let before = old_v.as_mut_ptr();
    println!("Before take: old_v = {old_v:?}, first element = {before:p}");

    // Move the original vector into new_v, leaving an empty vector in old_v.
    let new_v = take(&mut old_v);

    let after = new_v.as_ptr();
    println!("After take:  new_v = {new_v:?}, first element = {after:p}");
    println!("After take:  old_v = {old_v:?}");

    // The allocation and its elements did not move; new_v now owns them.
    assert_eq!(new_v, vec![1, 2]);
    assert_eq!(before.cast_const(), after);
    assert!(old_v.is_empty());

    // SAFETY: new_v still owns the allocation, its first element exists, and
    // no references to that element are used while we write through before.
    unsafe {
        *before = 99;
    }
    println!("After writing through before: new_v = {new_v:?}");
    assert_eq!(new_v, vec![99, 2]);
}

fn replace_demo() {
    let mut old_v = vec![1, 2];
    // Record the original allocation's first-element address.
    let before = old_v.as_ptr();
    println!("Before replace: old_v = {old_v:?}, first element = {before:p}");

    // Put [3, 4] into old_v and return its previous value, [1, 2].
    // Unlike take, replace lets us choose the replacement value.
    let new_v = replace(&mut old_v, vec![3, 4]);
    let after = new_v.as_ptr();
    println!("After replace: new_v = {new_v:?}, first element = {after:p}");
    println!("After replace: old_v = {old_v:?}");
    // new_v owns the original allocation; its elements stayed at this address.
    assert_eq!(before, after);
}
