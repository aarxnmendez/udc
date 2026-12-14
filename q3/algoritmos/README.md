# ⏱️ Algoritmos · Algorithms

Empirical complexity analysis in C. Each program times the algorithms on growing inputs and prints tables comparing the measured times with under-, tight and over-estimated bounds. The conclusions are in each lab's `informe.txt`.

| Lab | Algorithms | Report |
|---|---|---|
| [`p1`](p1/) | Fibonacci: naive recursive, iterative and logarithmic | [`informe.txt`](p1/informe.txt) |
| [`p2`](p2/) | Insertion sort and merge sort | [`informe.txt`](p2/informe.txt) |
| [`p3`](p3/) | Prim's minimum spanning tree with a heap | [`informe.txt`](p3/informe.txt) |

## Build and run

Needs `gcc` and `make`.

```bash
cd p1
make
```

`make` compiles, runs the measurements and cleans up the binary. A full run can take a few minutes.
