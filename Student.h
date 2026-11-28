#ifndef STUDENT_H
#define STUDENT_H
#include <string>

class Student {
private:
    int id;
    std::string name;
public:
    Student();
    Student(int studentId, const std::string& studentName);
    int getId() const;
    const std::string& getName() const;
    void display() const;
};
#endif
