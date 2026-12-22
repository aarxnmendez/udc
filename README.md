<div align="center">

# 💻 udc

**Lab work from my Computer Engineering degree at the University of A Coruña.**

<br/>

![FIC · UDC](https://img.shields.io/badge/FIC-UDC-0a5ca8)
![C](https://img.shields.io/badge/C-00599C?logo=c&logoColor=white)
![Java](https://img.shields.io/badge/Java-ED8B00?logo=openjdk&logoColor=white)
![OCaml](https://img.shields.io/badge/OCaml-EC6813?logo=ocaml&logoColor=white)
![MIPS](https://img.shields.io/badge/Assembly-MIPS-6E4C13)
![Status](https://img.shields.io/badge/status-in%20progress-brightgreen)

</div>

---

Every lab assignment I've handed in for the degree at the [Faculty of Computer Science (FIC)](https://www.fic.udc.es/), grouped by quarter. Each lab is a self-contained project you can build and run on its own.

> [!NOTE]
> Many of these labs were team projects, so author names have been removed from the code. Course materials (statements, slides and third-party tools) are not included, as they belong to the teaching staff. Only submitted work is published here.

## 📅 Q3 · Second year, first quarter

<table>
<tr>
<td width="50%" valign="top">

### 🐚 [Sistemas Operativos](q3/sistemas-operativos/)
*Operating Systems* - one Unix-like shell, extended lab after lab with system calls.

**P1** · Files: an open-file table (`open`, `close`, `dup`, `lseek`, reads and writes) and commands to create, delete and list files and directories, recursively too.<br/>
**P2** · Memory: `malloc`, shared memory and memory-mapped files, filling and dumping memory, copying between files and memory, and the process memory map.<br/>
**P3** · Processes: user credentials, priorities, environment variables, a custom search path, `fork`/`exec` and foreground or background jobs with a job list.

![C](https://img.shields.io/badge/C-00599C?style=flat-square&logo=c&logoColor=white) ![POSIX](https://img.shields.io/badge/POSIX-333333?style=flat-square&logo=linux&logoColor=white) ![Make](https://img.shields.io/badge/Make-427819?style=flat-square&logo=gnu&logoColor=white)

</td>
<td width="50%" valign="top">

### ⏱️ [Algoritmos](q3/algoritmos/)
*Algorithms* - measuring real running times and checking them against theoretical complexity, each lab with a written report.

**P1** · Fibonacci three ways (naive recursive, iterative and logarithmic) and how far apart they really are.<br/>
**P2** · Insertion sort vs. merge sort on ascending, descending and random input.<br/>
**P3** · Prim's minimum spanning tree with a min-heap, on dense and sparse graphs.

![C](https://img.shields.io/badge/C-00599C?style=flat-square&logo=c&logoColor=white) ![Make](https://img.shields.io/badge/Make-427819?style=flat-square&logo=gnu&logoColor=white)

</td>
</tr>
<tr>
<td width="50%" valign="top">

### 🧩 [Diseño de Software](q3/diseno-software/)
*Software Design* - object-oriented design in Java, tested with JUnit and documented with UML.

**P1** · Four small exercises with unit tests: string analysis and password rules, neighbour counting on a seat grid, triangle classification and an operation-queue calculator.<br/>
**P2** · Inheritance and polymorphism (a school model), sorting with `Comparable` and `Comparator`, a generic `Bag` collection, and class and sequence diagrams.<br/>
**P3** · A creature battle arena built on the State, Strategy and Observer patterns: status effects, moves, trainers, combat events and statistics.

![Java 21](https://img.shields.io/badge/Java%2021-ED8B00?style=flat-square&logo=openjdk&logoColor=white) ![Maven](https://img.shields.io/badge/Maven-C71A36?style=flat-square&logo=apachemaven&logoColor=white) ![JUnit 5](https://img.shields.io/badge/JUnit%205-25A162?style=flat-square&logo=junit5&logoColor=white)

</td>
<td width="50%" valign="top">

### 🔧 [Estructura de Computadores](q3/estructura-computadores/)
*Computer Structure* - how code runs on real hardware, and how to make it faster.

**P1-P3** · MIPS assembly on a pipelined processor simulator: data and control hazards, reordering instructions, delayed branches and loop unrolling, plus optimised rewrites of several programs.<br/>
**P4-P5** · Cache-friendly C: loop interchange and fusion, matrix transposition, padding, blocking, and array-of-structs vs. struct-of-arrays layouts, measured with Cachegrind.

![MIPS assembly](https://img.shields.io/badge/MIPS%20assembly-6E4C13?style=flat-square) ![C](https://img.shields.io/badge/C-00599C?style=flat-square&logo=c&logoColor=white) ![Cachegrind](https://img.shields.io/badge/Cachegrind-5A4FCF?style=flat-square&logo=valgrind&logoColor=white)

</td>
</tr>
<tr>
<td colspan="2" valign="top">

### λ [Paradigmas de Programación](q3/paradigmas-programacion/)
*Programming Paradigms* - functional programming in OCaml, one short lab per week.

**P1-P3** · Expressions, types and integer limits, first definitions and simple recursion.<br/>
**P4-P6** · Recursion on numbers: Collatz sequences, GCD, Fibonacci command-line tools, Towers of Hanoi, Peano naturals and currying.<br/>
**P7-P9** · Lists: rebuilding the `List` module, folds, tail recursion and an n-way merge sort.<br/>
**P10** · Backtracking: an escape route across a yard patrolled by moving robots, plus a variant where the prisoner can throw objects at them.<br/>
**P11** · Trees: binary trees, general trees and binary search trees, each as its own module.<br/>
**P12** · Imperative and object-oriented OCaml: trees stored in arrays, a queue class with rotations, and the loops of a small C-like interpreter (base code provided by the course).

![OCaml](https://img.shields.io/badge/OCaml-EC6813?style=flat-square&logo=ocaml&logoColor=white)

</td>
</tr>
</table>

## 📅 Q2 · First year, second quarter

<table>
<tr>
<td colspan="2" valign="top">

### 📋 [Programación II](q2/programacion-2/)
*Programming II* - abstract data types in C and building programs on top of them.

**P0** · A rational-number ADT, written with structs and with pointers.<br/>
**P1** · A project voting system on a list ADT with two interchangeable implementations: static array and dynamic linked list.<br/>
**P2** · Several committees, each with its own ordered list of projects: create, vote, disqualify, remove and show statistics.

![C](https://img.shields.io/badge/C-00599C?style=flat-square&logo=c&logoColor=white) ![CMake](https://img.shields.io/badge/CMake-064F8C?style=flat-square&logo=cmake&logoColor=white)

</td>
</tr>
</table>

## 🗂️ Structure

```
udc/
├── q2/
│   └── programacion-2/            # C · abstract data types and lists
└── q3/
    ├── algoritmos/                # C · complexity analysis
    ├── diseno-software/           # Java · OOP and design patterns
    ├── estructura-computadores/   # MIPS assembly and cache optimisation
    ├── paradigmas-programacion/   # OCaml · functional programming
    └── sistemas-operativos/       # C · Unix shell
```
