# Student Service System in C

A menu-driven console application written in **C**. It manages students with four classic data structures, each **implemented from scratch** without built-in containers:

| Data structure | Used for | Implementation |
|---|---|---|
| **Singly linked list** | Main student list: add, delete, search, display | Dynamic memory (`malloc` / `free`) |
| **Circular queue** | Students waiting for service (FIFO) | Fixed-size array with modular indexing |
| **Stack** | Students already served (LIFO) | Fixed-size array with a `top` index |
| **Binary search tree** | Fast search by student ID | Dynamic memory, recursive insert/search/traversal |

Developed as the mini project for the **CENG214 Data Structures** course (2025).

> 🇹🇷 **Türkçe özet:** CENG214 Veri Yapıları dersi için C dilinde yazılmış, menü tabanlı bir öğrenci hizmet sistemi. Bağlı liste, dairesel kuyruk, yığın ve ikili arama ağacı hazır kütüphane kullanılmadan sıfırdan yazıldı. Öğrenciler listeden kuyruğa alınıyor, hizmet verilen öğrenci kuyruktan çıkarılıp yığına ekleniyor ve öğrenci numarasıyla arama ikili arama ağacı üzerinden yapılıyor.

## How it works

```
Linked list ──► Circular queue ──serve──► Stack
     │
     └────────► Binary search tree (search by ID)
```

1. At startup, 8 sample students are inserted into the **linked list**.
2. The **service queue** is created from the linked list.
3. Serving a student **dequeues** them and immediately **pushes** them onto the served-students **stack** (queue–stack integration).
4. A **BST** keyed by student ID is built from the linked list. It gives *O(log n)* average search time, compared with *O(n)* for the list.
5. On exit, all dynamically allocated memory is freed. The list is freed iteratively and the tree with a post-order traversal.

### Menu

```
========== CENG214 Student Service System ==========
1.  Display linked list
2.  Delete student by ID
3.  Search student in linked list
4.  Create service queue from linked list
5.  Display queue
6.  Serve next student (dequeue -> push stack)
7.  Display stack
8.  Pop from stack
9.  Build BST
10. Display BST inorder
11. Search BST by ID
12. Exit
```

### Example session

```text
Loading students manually into the linked list...
8 students added to the linked list.

Enter choice: 1
===== STUDENT LIST =====
Ali Yilmaz | ID: 23021401 | Dept: CE | GPA: 3.45
Sara Kaya | ID: 23021402 | Dept: E | GPA: 3.10
...

Enter choice: 4
Queue created from linked list.

Enter choice: 6
Serving: Ali Yilmaz

Enter choice: 7
===== STACK (Served Students) =====
Ali Yilmaz | ID: 23021401

Enter choice: 9
Binary Search Tree created.

Enter choice: 11
Enter ID to search in BST: 23021404
Student Found in BST:
Lina Can | GPA: 3.75
```

### Error handling

| Situation | Program response |
|---|---|
| Queue full / empty | `Queue is full.` / `Queue is empty.` and the state stays unchanged |
| Stack full / empty | `Stack is full.` / `Stack is empty.` and the state stays unchanged |
| Unknown student ID (list or BST) | `Student not found.` |
| Invalid menu choice | `Invalid choice.` and the menu is shown again |
| Duplicate ID inserted into the BST | Ignored, so IDs stay unique |

## Time complexity

| Operation | Data structure | Complexity |
|---|---|---|
| Insert at end, search, delete by ID | Singly linked list | O(n) |
| Enqueue, dequeue | Circular queue | O(1) |
| Push, pop | Stack | O(1) |
| Insert, search by ID | Binary search tree | O(log n) on average, O(n) in the worst case |
| In-order traversal (sorted by ID) | Binary search tree | O(n) |

> **Note:** The sample IDs are inserted in increasing order (23021401 → 23021408), so the BST becomes *right-skewed* and behaves like a linked list. That is the O(n) worst case. A self-balancing tree such as an AVL tree, or inserting students in random order, would keep searches at O(log n).

## What this project demonstrates

- Implementing core data structures in C with pointers and `struct`s
- Dynamic memory management with `malloc` / `free`, freeing every node on exit
- A circular buffer that uses modular arithmetic and a `count` field to tell a full queue from an empty one
- Recursion for BST insert, search, in-order traversal and post-order deletion
- Combining several data structures in one workflow: list → queue → stack, and list → BST

## Build and run

Requires any C compiler, such as GCC, Clang or MinGW on Windows.

```bash
gcc src/student_system.c -o student_system
./student_system
```

## Project structure

```
├── src/student_system.c      # complete source code
└── docs/project_report.pdf   # project report: design, data structures, program flow
```

## Possible improvements

- Use a self-balancing BST (e.g. AVL) to guarantee O(log n) search
- Keep the queue and the BST in sync when a student is deleted from the list
- Let the user add new students from the menu and load or save them from a file
- Validate non-numeric menu input
- Grow the queue and stack dynamically instead of using a fixed capacity of 10

## Notes

- The student records in the code are made-up sample data.
- AI was used only to help understand parts of the code and to prepare the report template.
- Sources: [W3Schools C tutorial](https://www.w3schools.com/c/index.php) and the course slides.

## License

[MIT](LICENSE)
