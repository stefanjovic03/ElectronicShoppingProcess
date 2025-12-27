# Electronic Shopping Process

## 📌 Overview
Electronic Shopping Process is a console based shopping list management program written in C.
The user creates a shopping list, dynamically adds items with quantities, and finally prints the complete list
sorted in ascending ASCII order before the program terminates.

The focus of this project is dynamic memory management on the heap, robust input handling, and correct resource cleanup.

## ⚙️ Features
- 🛒 Dynamic shopping list creation
- 🧠 Full heap based memory management using malloc, realloc and free
- ✏️ Item names of arbitrary length stored on the heap
- 🔢 Quantity validation with detailed error handling
- 📋 Sorted output of items by name and quantity
- 🚪 Graceful termination using commands such as quit and done
- 🧹 Proper cleanup of all allocated memory before exit

## 🛠️ Technologies
- 💻 Programming language: C
- 📚 Concepts used:
  - Dynamic memory allocation (heap)
  - Pointers
  - Structs
  - Arrays
  - String handling with string.h
  - Input validation
  - Sorting algorithms

## ▶️ How to Build and Run
Compile the program:
```bash
gcc a3.c -o shopping
```

Run the program:
```bash
./shopping
```

## 🎓 What I Learned
- Managing dynamic memory safely using malloc, realloc and free
- Handling user input of arbitrary length without memory leaks
- Designing data structures for dynamically growing collections
- Sorting complex data structures based on multiple criteria
- Writing robust interactive console applications in C

## 📝 Notes
This project was originally developed as part of a university programming course.
This repository contains a cleaned portfolio version focused on memory safety,
correct resource management, and strict compliance with the assignment specification.

## 👤 Author

Stefan Jović  
Computer Science student at TU Graz
