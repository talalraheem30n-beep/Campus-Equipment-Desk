<div align="center">

# 🏫 Campus Equipment Desk

**CSL-221 | Data Structures and Algorithms Lab**  
*Bahria University Lahore Campus*

![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![IDE](https://img.shields.io/badge/IDE-Visual%20Studio-5C2D91?style=for-the-badge&logo=visualstudio&logoColor=white)
![Status](https://img.shields.io/badge/Status-Completed-2EA44F?style=for-the-badge)

A C++ console-based application for managing campus equipment borrowing, returns, waiting queues, activity logs, and pickup routing.

</div>

---

## 📖 About the Project

**Campus Equipment Desk** simulates a real-world campus lending desk in a clean C++ console interface. Students can check item availability, borrow and return equipment, join FIFO waiting lists, undo direct checkouts, inspect activity history, and find shortest-hop pickup routes across campus.

The project was built to demonstrate practical implementations of core **Data Structures and Algorithms** in a single integrated system.

---

## 📦 Seed Equipment Catalog

The application initializes with the following equipment records:

| ID | Equipment | Pickup Location |
| :---: | :--- | :--- |
| `105` | Projector | Lab |
| `101` | Calculator | Library |
| `108` | Charger | Help Desk |
| `103` | Adapter | Lab |

---

## ✨ Features

- 📋 **Catalog Management** — Display all equipment records and current availability status.
- 🔍 **ID Lookup** — Quickly search for equipment by its unique ID.
- 🔄 **Borrow & Return System** — Check out available items and validate returns against the current borrower.
- ⏳ **FIFO Waiting Lists** — Queue students using a circular queue and automatically hand off returned items to the next person in line.
- 📜 **Activity Logging** — Record checkout, return, and handoff events in a singly linked list.
- ↩️ **Undo Support** — Revert direct checkouts using a stack while keeping history consistent.
- 🧮 **Recursive Counting** — Count activity history nodes using recursion.
- 📊 **Non-Destructive Sorting** — Sort a copy of the catalog using Insertion Sort without changing the original order.
- 🗺️ **Campus Routing** — Find the fewest-link route between campus locations using BFS, including disconnected-location handling.

---

## 🧠 Data Structures & Algorithms

| Concept | Usage in Project |
| :--- | :--- |
| **Array** | Stores the fixed equipment catalog |
| **Structures (`struct`)** | Organizes equipment, queue, stack, and history node fields |
| **Circular Queue** | Manages per-item FIFO waiting lists |
| **Singly Linked List** | Stores dynamic activity history records |
| **Stack** | Handles undo operations for direct checkouts |
| **Recursion** | Counts total history nodes |
| **Linear Search** | Finds equipment records by ID |
| **Insertion Sort** | Sorts a separate copy of the catalog |
| **Graph (Adjacency Matrix)** | Models campus pickup locations and links |
| **Breadth-First Search (BFS)** | Finds a fewest-link route from the Gate to the pickup point |

> *Note: Additional theoretical traces and algorithm comparisons are included in the accompanying lab assessment sheet.*

---

## 🛠️ Technologies Used

- **C++**
- **Visual Studio**
- **Standard C++ Libraries** (`<iostream>`, `<string>`)

---

## 🚀 How to Run

1. **Clone or download** this repository:
   ```bash
   git clone [https://github.com/talalraheem30n-beep/Campus-Equipment-Desk.git](https://github.com/talalraheem30n-beep/Campus-Equipment-Desk.git)
   ```
2. Open **Visual Studio**.
3. Create or open a **C++ Console Application** project.
4. Add `Campus_Equipment_Desk_Short.cpp` to your project's source files.
5. **Build** the solution (`Ctrl + Shift + B`).
6. **Run** the program using **`Ctrl + F5`**.

---

## 📂 Project Structure

```text
Campus-Equipment-Desk/
│
├── Campus_Equipment_Desk_Short.cpp   # Main C++ source code
└── README.md                         # Project documentation
```

---

## 🎓 Academic Information

| Detail | Information |
| :--- | :--- |
| **Project** | Campus Equipment Desk |
| **Course** | CSL-221 Data Structures and Algorithms Lab |
| **University** | Bahria University Lahore Campus |
| **Student** | Talal Raheem |
| **Registration No.** | `03-109242-028` |
| **Instructor** | Huzaifa Bin Munir |

---

<div align="center">

*Developed as an individual academic lab assessment to demonstrate the implementation and application of Data Structures and Algorithms in C++.*

</div>
