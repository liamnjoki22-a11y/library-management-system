#include "Library.h"
#include "string_utils.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>

namespace fs = std::filesystem;

static std::string readLine(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}
static int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "Please enter a valid number.\\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

Library::Library(const std::string& directory)
    : nextBookId(1), nextStudentId(1), dataDirectory(directory) {
    std::error_code ec;
    fs::create_directories(dataDirectory, ec);
    loadBooks();
    loadStudents();
}
void Library::loadBooks() {
    std::ifstream in(dataDirectory + "/books.txt");
    int id, borrowed, borrowerId;
    std::string title, author;
    while (in >> id >> borrowed >> borrowerId) {
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\\n');
        if (!std::getline(in, title) || !std::getline(in, author)) break;
        Book b(id, title, author);
        if (borrowed) b.borrow(borrowerId);
        books.push_back(b);
        nextBookId = std::max(nextBookId, id + 1);
    }
}
void Library::loadStudents() {
    std::ifstream in(dataDirectory + "/students.txt");
    int id;
    std::string name;
    while (in >> id) {
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\\n');
        if (!std::getline(in, name)) break;
        students.emplace_back(id, name);
        nextStudentId = std::max(nextStudentId, id + 1);
    }
}
void Library::saveBooks() const {
    std::ofstream out(dataDirectory + "/books.txt");
    for (const auto& b : books) {
        out << b.getId() << ' ' << (b.isBorrowed() ? 1 : 0) << ' ' << b.getBorrowerId() << '\\n'
            << b.getTitle() << '\\n' << b.getAuthor() << '\\n';
    }
}
void Library::saveStudents() const {
    std::ofstream out(dataDirectory + "/students.txt");
    for (const auto& s : students) out << s.getId() << '\\n' << s.getName() << '\\n';
}
Book* Library::findBook(int id) {
    for (auto& b : books) if (b.getId() == id) return &b;
    return nullptr;
}
Student* Library::findStudent(int id) {
    for (auto& s : students) if (s.getId() == id) return &s;
    return nullptr;
}
void Library::run() {
    while (true) {
        std::cout << "\\n===== CAMPUS LIBRARY SYSTEM =====\\n"
                  << "1. Add book\\n2. List books\\n3. Search books\\n4. Register student\\n"
                  << "5. List students\\n6. Borrow book\\n7. Return book\\n8. Save and exit\\n";
        int choice = readInt("Choose an option: ");
        if (choice == 1) {
            std::string title = readLine("Book title: ");
            std::string author = readLine("Author: ");
            if (title.empty() || author.empty()) { std::cout << "Title and author cannot be empty.\\n"; continue; }
            books.emplace_back(nextBookId++, title, author);
            saveBooks();
            std::cout << "Book added successfully.\\n";
        } else if (choice == 2) {
            if (books.empty()) std::cout << "No books have been added yet.\\n";
            for (const auto& b : books) b.display();
        } else if (choice == 3) {
            std::string term = readLine("Search title or author: ");
            bool found = false;
            for (const auto& b : books) {
                if (contains_case_insensitive(b.getTitle().c_str(), term.c_str()) ||
                    contains_case_insensitive(b.getAuthor().c_str(), term.c_str())) {
                    b.display(); found = true;
                }
            }
            if (!found) std::cout << "No matching books found.\\n";
        } else if (choice == 4) {
            std::string name = readLine("Student full name: ");
            if (name.empty()) { std::cout << "Name cannot be empty.\\n"; continue; }
            students.emplace_back(nextStudentId++, name);
            saveStudents();
            std::cout << "Student registered successfully.\\n";
            students.back().display();
        } else if (choice == 5) {
            if (students.empty()) std::cout << "No students registered yet.\\n";
            for (const auto& s : students) s.display();
        } else if (choice == 6) {
            int bookId = readInt("Book ID: ");
            int studentId = readInt("Student ID: ");
            Book* b = findBook(bookId);
            if (!b) std::cout << "Book ID not found.\\n";
            else if (!findStudent(studentId)) std::cout << "Student ID not found. Register the student first.\\n";
            else if (b->isBorrowed()) std::cout << "That book is already borrowed.\\n";
            else { b->borrow(studentId); saveBooks(); std::cout << "Book borrowed successfully.\\n"; }
        } else if (choice == 7) {
            int bookId = readInt("Book ID to return: ");
            Book* b = findBook(bookId);
            if (!b) std::cout << "Book ID not found.\\n";
            else if (!b->isBorrowed()) std::cout << "That book is not currently borrowed.\\n";
            else { b->giveBack(); saveBooks(); std::cout << "Book returned successfully.\\n"; }
        } else if (choice == 8) {
            saveBooks(); saveStudents();
            std::cout << "Records saved. Goodbye!\\n";
            return;
        } else std::cout << "Choose a number from 1 to 8.\\n";
    }
}
