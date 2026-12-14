# 🐚 Sistemas Operativos · Operating Systems

A Unix-like shell in C, extended in every lab with new system calls. Each folder is the full shell at that point of the course.

| Lab | Focus |
|---|---|
| [`p1`](p1/) | Files and directories, open-file table |
| [`p2`](p2/) | Memory: `malloc`, shared memory, mapped files |
| [`p3`](p3/) | Processes, credentials, environment and jobs |

## Build and run

Needs `gcc` and `make` on Linux (it also builds on macOS).

```bash
cd p3
make
./p3
```

Type `help` inside the shell to list the commands, and `bye` or `exit` to quit.
