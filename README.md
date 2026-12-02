# DSA3 — Lab Work & Exercises

[![Language](https://img.shields.io/badge/Language-C%20%2F%20C%2B%2B-00599C?style=flat-square&logo=c%2B%2B&logoColor=white)](https://en.cppreference.com/)
[![Level](https://img.shields.io/badge/Level-L2%20Computer%20Science-2ea44f?style=flat-square)]()
[![University](https://img.shields.io/badge/Institution-ESST-blue?style=flat-square)]()
[![Semester](https://img.shields.io/badge/Semester-3-orange?style=flat-square)]()

> Practical lab implementations (**TP**) and tutorial worksheets (**TD**) for the **Data Structures & Algorithms 3 (DSA3)** module at **École Supérieure des Sciences et Technologies (ESST)**, supervised by **Dr. B. Bessaa**. Solutions are written in **C** and **C++**.

---

## Repository Structure

```text
ASD3-L2/
├── TD Exercices/
│   └── ASD-3-Serie-0/      # Series 0 tutorial solutions (.cpp / .hpp)
├── TP Exercices/
│   ├── TP Lab 2/           # Linked lists implementations (.c)
│   ├── TP Lab 3/           # Stacks & queues implementations (.c)
│   └── TP Lab 4/           # Recursion implementations (.c / .cpp)
└── README.md
```

---

## Practical Labs (`TP Exercices`)

### TP Lab 2 — Linked Lists
*Subject reference:* `TP Lab 2/Lab-2.pdf`

| File | Data Structure | Key Operations Implemented |
| :--- | :--- | :--- |
| **`main.c`** | Singly Linked List | LIFO & FIFO creation, display, delete by value, remove duplicates, prefix check |
| **`main2.c`** | Doubly Linked List | Creation, display, delete by value, right rotation, suffix check |
| **`main3.c`** | Circular Linked List | Iterative word transformation (`A -> BAC`, `B -> CAB`, `C -> empty`) with step-by-step display |

---

### TP Lab 3 — Stacks & Queues
*Subject reference:* `TP Lab 3/Lab-3.pdf`

| File | Description |
| :--- | :--- |
| **`Lab2-1.c` – `Lab2-3.c`** | Linked list prerequisite/reference implementations |
| **`Lab3-1.c`** | **Stacks:** Create, display, count occurrences, delete multiples of a value, reverse last `K` elements, prefix check |
| **`Lab3-2.c`** | **Queues:** Create, display, count occurrences, delete multiples of a value, reverse last `K` elements, prefix check |
| **`Lab3-3.c`** | **Queue Algorithm:** Reverses the first `K` elements of a queue |

---

### TP Lab 4 — Recursion
*Subject reference:* `TP Lab 4/Lab-4.pdf`

| File | Focus | Recursive Functions Implemented |
| :--- | :--- | :--- |
| **`Lab4-1.cpp`** | Integers | Display even digits of `n` (right to left), binary-to-decimal conversion, GCD, and LCM |
| **`Lab4-2.cpp`** | Linked Lists | Display elements of `L` in reverse order, sum of first `K` elements, sum of last `K` elements |
| **`Lab4-3.c`** | Stacks | `InsertBottom` (insert `V` at bottom of stack) and `ReverseStack` (using `InsertBottom`) |
| **`LibStackQueue.c`** | Helper Library | Shared stack and queue primitives used by `Lab4-3.c` (and Lab 3 files) |

---

## Tutorial Exercises (`TD Exercices`)

### Series 0 — Reminders on Basics of Algorithms
*Subject reference:* `TD Exercices/ASD-3-Serie-0/Series 0_revision-2027.pdf`

| File | Focus | Key Concepts & Operations |
| :--- | :--- | :--- |
| **`Exercise_1.cpp`** | Numerical Methods | Iterative approximation of the cubic root of a real number $A \ge 0$ until $|x_{n+1} - x_n| < 10^{-6}$ |
| **`Exercise_2.cpp`** | 1D Arrays | Removing all null (`0`) values from an integer array `T` of size $N \le 100$ |
| **`Exercise_3.hpp`** | Pointers & Parameter Passing | Tracing list mutations and pointer traversal across pass-by-value (`I/`) vs. pass-by-reference (`IO/`) procedures |
| **`Exercise_4.cpp`** | Linked Lists & Strings | Declaration of a word list (max 25 chars), `Palindrome` check, `DetachPal` node extraction, and building `LP` in inverse order |

im Contributing