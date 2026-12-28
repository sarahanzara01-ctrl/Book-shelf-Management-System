# 📚 Bookshelf Management System

## Project Overview
The Bookshelf Management System is a C-based application developed to organize and manage book inventories. It uses multithreading and synchronization mechanisms to perform sorting and inventory updates.

## Features
- Add books with title, genre, and publication year.
- Sort books by title, genre, or publication year.
- Update and display the sorted inventory.
- Display manually entered book information.
- Use multithreading for sorting and inventory operations.
- Synchronize threads using mutexes and semaphores.

## Technologies Used
- C Programming Language
- POSIX Threads (Pthreads)
- Mutex
- Semaphores
- Linux

## Compilation
```bash
gcc bookshelf.c -o bookshelf -pthread
```

## Execution
```bash
./bookshelf
```

## Learning Outcomes
- Understanding multithreading.
- Implementing thread synchronization.
- Working with mutexes and semaphores.
- Managing shared resources in concurrent programming.
