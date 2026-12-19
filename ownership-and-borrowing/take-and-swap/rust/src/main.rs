use std::mem::{swap, take};

fn main() {
    println!("--- swap ---");
    swap_demo();
    println!("\n--- take ---");
    take_demo();
}

fn swap_demo() {
    let mut s1 = "s1".to_string();
    let mut s2 = "s2".to_string();

    println!("Before swap: s1 = {s1}, s2 = {s2}");
    // Exchange the values while both variables remain usable.
    swap(&mut s1, &mut s2);
    println!("After swap:  s1 = {s1}, s2 = {s2}");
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
