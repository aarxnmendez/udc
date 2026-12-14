# 🔧 Estructura de Computadores · Computer Structure

How code runs on the hardware: MIPS assembly on a pipelined processor, and C programs tuned to use the cache well.

| Lab | Focus | Language |
|---|---|---|
| [`p1`](p1/) | First MIPS programs on the pipeline | Assembly |
| [`p2`](p2/) | Data hazards and instruction reordering | Assembly |
| [`p3`](p3/) | Branches, delayed branches and loop unrolling, plus [extra optimised programs](p3/additional-codes/) | Assembly |
| [`p4`](p4/) | Loop interchange and fusion, transposition, AoS vs. SoA | C |
| [`p5`](p5/) | Blocking, padding and data structure layout | C |

## Build and run

**Assembly (p1 to p3):** open the `.s` files in the course's MIPS pipeline simulator, Simula3MS (not included in this repo).

**C (p4 and p5):** `cachegrind.sh` compiles a program, times it and runs it under Valgrind's Cachegrind to count cache misses. Needs `gcc` and Valgrind on Linux.

```bash
cd p4
./cachegrind.sh codigos/S4-intercambio.c
```
