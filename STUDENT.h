#pragma once
#include <iostream>

class STUDENT {
private:
    char* fullName;
    int groupNumber;
    char** subjects;
    int* grades;
    int subjectsCount;
    int subjectsCapacity;

    void resizeSubjects();
    void freeMemory();
    void copyFrom(const STUDENT& other);

public:
    STUDENT();
    STUDENT(const char* fullName, int groupNumber, char** subjects, int* grades, int subjectsCount);
    STUDENT(const STUDENT& other);
    ~STUDENT();

    void input();
    void output() const;
    double calculateAverageGrade() const;
    bool hasGradeTwo() const;

    char* getFullName() const { return fullName; }
    int getGroupNumber() const { return groupNumber; }

    void setFullName(const char* name);
    void setGroupNumber(int number);

    STUDENT& operator=(const STUDENT& other);
    friend std::ostream& operator<<(std::ostream& os, const STUDENT& student);
    friend std::istream& operator>>(std::istream& is, STUDENT& student);
};
