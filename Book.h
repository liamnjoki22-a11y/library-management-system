#ifndef BOOK_H
#define BOOK_H
#include <string>

class Book {
private:
    int id;
    std::string title;
    std::string author;
    bool borrowed;
    int borrowerId;
public:
    Book();
    Book(int bookId, const std::string& bookTitle, const std::string& bookAuthor);
    int getId() const;
    const std::string& getTitle() const;
    const std::string& getAuthor() const;
    bool isBorrowed() const;
    int getBorrowerId() const;
    void borrow(int studentId);
    void giveBack();
    void display() const;
};
#endif
