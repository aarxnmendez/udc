# 📋 Programación II · Programming II

Abstract data types in C, and programs built on top of them that read commands from a file and print the results.

| Lab | Focus |
|---|---|
| [`p0`](p0/) | A rational-number ADT, with structs and with pointers |
| [`p1`](p1/) | A project voting system on a list ADT, static or dynamic |
| [`p2`](p2/) | Committees, each with its own ordered list of projects |

## Build and run

Needs `gcc`. Each lab also has a `CMakeLists.txt` for CMake or CLion.

```bash
# p1: choose the list with -DSTATIC_LIST or -DDYNAMIC_LIST
cd p1
gcc -Wall -Wextra -DDYNAMIC_LIST dynamic_list.c main.c -o main
./main script_minimos/new.txt

# p2
cd ../p2
gcc -Wall -Wextra project_list.c committee_list.c main.c -o main
./main script_minimos/create.txt
```

`script.sh` builds the program and compares its output with the reference files in `script_minimos/` (Linux).
