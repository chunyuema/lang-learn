use std::{mem::swap, println};

fn main() {
    // Add your mem::take and mem::swap examples here.
    swap_demo();
}

fn swap_demo() {
    let mut s1 = "s1".to_string();
    let mut s2 = "s2".to_string();
    swap(&mut s1, &mut s2);
    println!("{}, {}", s1, s2);
}

fn take_demo()
