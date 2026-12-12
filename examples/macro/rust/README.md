# Rust declarative macros

From the repository root, run the examples with Cargo through the topic runner.

```sh
./run macro
./run macro --input
```

The second command also prompts for a floating-point number. Enter a value such as `3.14`.

| Macro | What to look for |
| --- | --- |
| `our_macro!` | Literal tokens match exactly. A comma chooses addition and a semicolon chooses multiplication. |
| `capturing_types!` | The `ty` fragment supplies a type. Casting `2.3` to `i32` truncates it before addition, giving `12` instead of the `f32` result `12.3`. The one-argument arm parses input using the supplied type. |
| `use_identifiers!` | The captured `ident` names the caller’s mutable binding. The expansion increments `x` from `4` to `5`. |
| `create_functions!` | The invocation names a new function and its parameter. The generated parameter `x` gets `15.0` from the call to `echo`. |
| `repeating_patterns!` | The `*` repetition accepts zero or more expressions. The empty invocation produces an empty string. The two arms show comma separators and semicolon terminators. |
| `repeating_patterns_for_vec!` | The expansion pushes each captured expression into a vector in order. |
