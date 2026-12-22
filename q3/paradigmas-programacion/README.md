# λ Paradigmas de Programación · Programming Paradigms

Functional programming in OCaml, one short lab per week. Most labs are small modules with an `.mli` interface and its `.ml` implementation.

| Lab | Topics |
|---|---|
| [`p1`](p1/) | Expressions and first programs |
| [`p2`](p2/) | Types and integer limits |
| [`p3`](p3/) | Definitions and simple recursive functions |
| [`p4`](p4/) | Collatz sequences and GCD |
| [`p5`](p5/) | Fibonacci command-line programs |
| [`p6`](p6/) | Towers of Hanoi, Peano naturals and currying |
| [`p7`](p7/) | Rebuilding the `List` module |
| [`p8`](p8/) | Folds and list utilities |
| [`p9`](p9/) | Tail recursion and n-way merge sort |
| [`p10`](p10/) | Backtracking: escaping a yard of moving robots |
| [`p11`](p11/) | Binary trees, general trees and binary search trees |
| [`p12`](p12/) | Array-based trees, a queue class and a small C-like interpreter (base code provided by the course) |

## Build and run

Needs OCaml.

Run a script:

```bash
ocaml p1/pi.ml
```

Load a module in the interactive toplevel and try its functions:

```bash
ocaml -init p6/hanoi.ml
```

Compile one of the command-line programs:

```bash
cd p5
ocamlc -o fibto fibto.ml
./fibto 100
```
