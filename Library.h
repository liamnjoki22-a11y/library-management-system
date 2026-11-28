#ifndef LIBRARY_H
#define LIBRARY_H
#include <string>
#include <vector>
#include "Book.h"
#include "Student.h"

class Library {
private:
    std::vector<Book> books;
    std::vector<Student> students;
    int nextBookId;
    int nextStudentId;
    std::string dataDirectory;
    void loadBooks();
    void loadStudents();
    void saveBooks() const;
    void saveStudents() const;
    Book* findBook(int id);
    Student* findStudent(int id);
public:
    explicit Library(const std::string& directory = "data");
    void run();
};
#endif
