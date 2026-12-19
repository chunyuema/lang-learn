#[derive(Debug)]
struct Data {
    string: String,
    vector: Vec<String>,
    integer: u8,
}

fn main() {
    partial_move_of_struct();
    match_option_by_value();
    match_option_by_reference();
    match_option_by_as_ref();
    match_option_by_as_mutable_ref();
}

fn partial_move_of_struct() {
    println!("\n-- Partial move from a struct --");
    let data = Data {
        string: String::from("Hi"),
        vector: vec!["v1".to_string(), "v2".to_string()],
        integer: 23,
    };

    let s = data.string; // Moves the String out of data.
    let v = &data.vector; // Borrows another field.
    let i = data.integer; // Copies the u8; data.integer remains usable.

    println!("Moved string: {s}");
    println!("Borrowed vector: {v:?}");
    println!("Copied integer: {i} (still in data: {})", data.integer);

    // These do not compile: data.string was moved, so the whole data value
    // cannot be borrowed either. Its other fields are still available.
    // println!("{:?}", data.string);
    // println!("{:?}", data);
}

fn match_option_by_value() {
    println!("\n-- Match Option<String> by value --");
    let some_option = Some(String::from("Alice"));
    match some_option {
        // Matching by value moves the String into inner_value.
        Some(inner_value) => println!("Moved name: {inner_value}"),
        None => println!("No name provided"),
    }
    // The Some payload was moved, so some_option cannot be borrowed here.
    // println!("{:?}", some_option);
}

fn match_option_by_reference() {
    println!("\n-- Match &Option<String> --");
    let some_option = Some(String::from("Bob"));
    // &some_option has type &Option<String>. Match ergonomics let the
    // Some pattern match through that reference.
    match &some_option {
        // inner_value is &String; the String is borrowed, not moved.
        Some(inner_value) => println!("Borrowed name: {inner_value}"),
        None => println!("No name provided"),
    }
    println!("Option still available: {some_option:?}");
}

fn match_option_by_as_ref() {
    println!("\n-- Match Option<&String> using as_ref() --");
    let some_option = Some(String::from("Claire"));
    // as_ref() borrows the original Option and produces an Option<&String>.
    match some_option.as_ref() {
        // inner_value is &String, the reference inside Some.
        Some(inner_value) => println!("Borrowed name: {inner_value}"),
        None => println!("No name provided"),
    }
    println!("Option still available: {some_option:?}");
}

fn match_option_by_as_mutable_ref() {
    println!("\n-- Match Option<&mut String> using as_mut() --");
    // The Option must be mutable to borrow its contents mutably.
    let mut some_option = Some(String::from("David"));
    // as_mut() borrows the Option mutably and produces an Option<&mut String>.
    match some_option.as_mut() {
        // inner_value is &mut String, the reference inside Some.
        Some(inner_value) => {
            println!("Name before change: {inner_value}");
            // Dereference to replace the String stored in the original Option.
            *inner_value = String::from("Dave");
            println!("Name after change: {inner_value}");
        }
        None => println!("No name provided"),
    }
    // The mutable borrow has ended, so the updated Option can be used again.
    println!("Option after the match: {some_option:?}");
}
