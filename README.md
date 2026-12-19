# Language Learning by Comparison

A collection of small, runnable programs for exploring how programming languages work and comparing how they express the same ideas. Read the code alongside its output to see the behavior being demonstrated.

## Running the code

From the repository root, list the available samples and their IDs:

```sh
./run list
```

Run a sample using an ID from the list, or run them all:

```sh
./run <sample-id>
./run all
```

The runners compile the programs as needed and show their output. Some samples intentionally demonstrate failures; their runners identify and contain those failures where appropriate.

You need Cargo and a C++ compiler to run the full collection. Individual samples may require particular compiler or language versions; see their source directories for details. Rust programs can also be run directly from the directory containing their `Cargo.toml` with `cargo run` (or `cargo run --bin <name>` when there are multiple binaries).

## Repository layout

Code is grouped by concept, with language-specific implementations together where applicable. Each sample includes its source and a `run.sh` script. The root `run` script discovers samples through its list of IDs, and `harness.sh` provides shared helpers for running them and displaying their output.
