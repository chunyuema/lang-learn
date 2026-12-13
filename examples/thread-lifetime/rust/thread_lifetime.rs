use std::{eprintln, panic, thread};

fn task1() {
    eprintln!("Task 1 is running now");
}

fn program() {
    let t1 = thread::spawn(task1);
    let data = vec![0, 1, 2];
    let _ = data[4];
    eprintln!("program: about to call join()");
    t1.join().unwrap();
    eprintln!("program: join() returned");
}

fn main() {
    let res = panic::catch_unwind(program);
    eprintln!("caught panic: {}", res.is_err());
    eprintln!("main is still running.");
}
