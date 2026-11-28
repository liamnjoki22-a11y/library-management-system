#include "Student.h"
#include <iostream>

Student::Student() : id(0) {}
Student::Student(int studentId, const std::string& studentName) : id(studentId), name(studentName) {}
int Student::getId() const { return id; }
const std::string& Student::getName() const { return name; }
void Student::display() const { std::cout << "Student ID: " << id << " | Name: " << name << '\n'; }
