# Library Management System - MCA Mini Project

A comprehensive Library Management System built in C++ demonstrating OOP concepts, data structures, and inheritance.

## Features

- **Book Management**: Add, remove, view books
- **Member Management**: Add, remove, view members
- **Borrowing System**: Borrow and return books
- **Transaction History**: Track all operations
- **Statistics**: Library overview

## Compilation

```bash
make
```

## Usage

```bash
# Run demo
make demo

# Run application
make run

# Clean files
make clean
```

## Code Structure

- **Classes**: Book, Member, Transaction, Library, MenuSystem
- **Inheritance**: Item (base) → Book, Member (derived)
- **Data Structures**: Linked List (books), Stack (transactions), Vector (members)
- **OOP Concepts**: Encapsulation, Polymorphism, Inheritance

## Demo

The system includes a demo that shows:

- Adding sample books and members
- Borrowing operations
- Transaction tracking
- Statistics display

## Requirements

- C++11 compatible compiler
- Make utility
