#include "Book.h"
#include <iostream>

Book::Book() : id(0), borrowed(false), borrowerId(0) {}
Book::Book(int bookId, const std::string& bookTitle, const std::string& bookAuthor)
    : id(bookId), title(bookTitle), author(bookAuthor), borrowed(false), borrowerId(0) {}
int Book::getId() const { return id; }
const std::string& Book::getTitle() const { return title; }
const std::string& Book::getAuthor() const { return author; }
bool Book::isBorrowed() const { return borrowed; }
int Book::getBorrowerId() const { return borrowerId; }
void Book::borrow(int studentId) { borrowed = true; borrowerId = studentId; }
void Book::giveBack() { borrowed = false; borrowerId = 0; }
void Book::display() const {
    std::cout << "ID: " << id << " | Title: " << title << " | Author: " << author
              << " | Status: " << (borrowed ? "Borrowed by student " + std::to_string(borrowerId) : "Available")
              << '\n';
}
