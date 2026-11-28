# CampusLibrarySystem

A beginner-friendly console-based campus library management system written in C++17, with a small C utility module.

## Features
- Add and list books
- Register students
- Search books by title or author
- Borrow and return books
- Show currently borrowed books
- Save/load book and student records from text files

## Requirements
- GNU GCC / G++ (C++17 support)
- Windows users can open the folder in Code::Blocks by creating a Console Application project and adding the `.cpp` and `.c` files, or build with MinGW from the terminal.

## Build with Make
Run from this folder:
```sh
make
./CampusLibrarySystem
```
On Windows, the output executable will be `CampusLibrarySystem.exe`.

## Code::Blocks setup
1. Extract the ZIP.
2. Open Code::Blocks.
3. Choose **File > New > Project > Console Application > C++**.
4. Name it `CampusLibrarySystem`.
5. Add all `.cpp` files under `src/cpp/` and `src/c/` to the project. Add `src/headers/` to the compiler's search directories if needed.
6. Build and Run.

The program creates `data/books.txt` and `data/students.txt` in the current working directory when records are saved. For a class assignment, test each menu option before submitting.
