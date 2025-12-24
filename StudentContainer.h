#pragma once
#include "STUDENT.h"

class StudentContainer {
private:
    STUDENT** students;
    int size;
    int capacity;

    void resize();
    void freeMemory();

public:
    StudentContainer(int initialCapacity = 5);
    StudentContainer(const StudentContainer& other);
    ~StudentContainer();

    void addStudent(STUDENT* student);
    void removeStudent(int index);
    void sortStudentsByAverageGrade();
    void displayStudentsWithGradeTwo() const;
    void displayAllStudents() const;
    int getSize() const { return size; }

    StudentContainer& operator=(const StudentContainer& other);
};
