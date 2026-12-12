// Match an empty invocation, literal tokens, or two expressions.
// The separator selects the operation.
macro_rules! our_macro {
    () => {
        1 + 1
    };
    (something random) => {
        println!("Matched the literal tokens `something random`.");
    };
    ($e1: expr, $e2: expr) => {
        $e1 + $e2
    };
    ($e1: expr; $e2: expr) => {
        $e1 * $e2
    };
}

// A `ty` fragment lets the caller choose the parse or cast type.
macro_rules! capturing_types {
    ($t: ty) => {{
        let mut line = String::new();
        std::io::stdin()
            .read_line(&mut line)
            .expect("failed to read input");
        let value: $t = line.trim().parse().expect("invalid input");
        value
    }};

    // Cast each operand before adding.
    ($a: expr, $b: expr, $t: ty) => {
        $a as $t + $b as $t
    };
}

// The captured identifier refers to the caller’s existing binding.
macro_rules! use_identifiers {
    ($var: ident) => {
        $var += 1;
    };
}

// The expansion declares a function with its own parameter binding.
macro_rules! create_functions {
    ($func_name: ident, $input: ident, $input_type: ty, $output_type: ty) => {
        fn $func_name($input: $input_type) -> $output_type {
            println!(
                "Called {} with parameter named {}",
                stringify!($func_name),
                stringify!($input)
            );
            $input
        }
    };
}

// Repeat the push once per matched expression. Both arms accept zero items.
macro_rules! repeating_patterns {
    ($($some_str:expr),*) => {{
        #[allow(unused_mut)] // An empty invocation emits no pushes.
        let mut tmp = String::new();
        $(tmp.push_str($some_str);)*
        tmp
    }};
    ($($some_str:expr;)*) => {{
        #[allow(unused_mut)] // An empty invocation emits no pushes.
        let mut tmp = String::new();
        $(tmp.push_str($some_str);)*
        tmp
    }};
}

// The same repetition pattern can build a vector.
macro_rules! repeating_patterns_for_vec {
    ($($element: expr),*) => {{
        #[allow(unused_mut)] // An empty invocation emits no pushes.
        let mut some_vec = Vec::new();
        $(some_vec.push($element);)*
        some_vec
    }};
}

fn main() {
    println!("Empty pattern: {}", our_macro!());
    our_macro!(something random);
    println!("Comma adds: {}", our_macro!(2, 3));
    println!("Semicolon multiplies: {}", our_macro!(2; 3));

    println!("Cast operands to f32: {}", capturing_types!(10, 2.3, f32));
    println!("Cast operands to i32: {}", capturing_types!(10, 2.3, i32));

    let mut x = 4;
    use_identifiers!(x);
    println!("Caller’s x after increment: {x}");

    // This x names the generated parameter. Its value comes from the call below.
    create_functions!(echo, x, f32, f32);
    println!("Generated function returned: {}", echo(15.0));

    println!("Zero strings: {:?}", repeating_patterns!());
    println!(
        "Comma-separated strings: {:?}",
        repeating_patterns!("hello ", "hi")
    );
    println!(
        "Semicolon-separated strings: {:?}",
        repeating_patterns!("au revoir "; "bye";)
    );
    println!(
        "Vector: {:?}",
        repeating_patterns_for_vec!("apple", "pear", "strawberry")
    );

    if std::env::args().any(|arg| arg == "--input") {
        println!("Enter a floating-point number:");
        let value = capturing_types!(f32);
        println!("You entered: {value}");
    }
}
