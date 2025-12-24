#include "StudentContainer.h"
#include <iostream>
#include <algorithm>

StudentContainer::StudentContainer(int initialCapacity) : size(0), capacity(initialCapacity) {
    students = new STUDENT*[capacity];
    std::cout << "[StudentContainer] Вызван конструктор по умолчанию" << std::endl;
}

StudentContainer::StudentContainer(const StudentContainer& other) : size(other.size), capacity(other.capacity) {
    students = new STUDENT*[capacity];

    for (int i = 0; i < size; ++i) {
        students[i] = new STUDENT(*other.students[i]);
    }

    std::cout << "[StudentContainer] Вызван конструктор копирования" << std::endl;
}

StudentContainer::~StudentContainer() {
    freeMemory();
    std::cout << "[StudentContainer] Вызван деструктор" << std::endl;
}

void StudentContainer::freeMemory() {
    for (int i = 0; i < size; ++i) {
        delete students[i];
    }
    delete[] students;

    students = nullptr;
    size = 0;
    capacity = 0;
}

void StudentContainer::resize() {
    if (size >= capacity) {
        int newCapacity = capacity * 2;
        STUDENT** newStudents = new STUDENT*[newCapacity];

        for (int i = 0; i < size; ++i) {
            newStudents[i] = students[i];
        }

        delete[] students;
        students = newStudents;
        capacity = newCapacity;
    }
}

void StudentContainer::addStudent(STUDENT* student) {
    if (!student) {
        throw std::invalid_argument("Нельзя добавить nullptr");
    }

    resize();
    students[size++] = student;
    std::cout << "Студент добавлен в контейнер" << std::endl;
}

void StudentContainer::removeStudent(int index) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Неверный индекс студента");
    }

    delete students[index];

    for (int i = index; i < size - 1; ++i) {
        students[i] = students[i + 1];
    }

    size--;
    std::cout << "Студент удален из контейнера" << std::endl;
}

void StudentContainer::sortStudentsByAverageGrade() {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (students[j]->calculateAverageGrade() > students[j + 1]->calculateAverageGrade()) {
                std::swap(students[j], students[j + 1]);
            }
        }
    }
    std::cout << "Студенты отсортированы по возрастанию среднего балла" << std::endl;
}

void StudentContainer::displayStudentsWithGradeTwo() const {
    bool found = false;

    std::cout << "\nСтуденты, имеющие хотя бы одну оценку 2:" << std::endl;
    std::cout << "----------------------------------------" << std::endl;

    for (int i = 0; i < size; ++i) {
        if (students[i]->hasGradeTwo()) {
            std::cout << students[i]->getFullName() << " (группа " << students[i]->getGroupNumber() << ")" << std::endl;
            found = true;
        }
    }

    if (!found) {
        std::cout << "Таких студентов нет" << std::endl;
    }
}

void StudentContainer::displayAllStudents() const {
    if (size == 0) {
        std::cout << "Контейнер пуст" << std::endl;
        return;
    }

    std::cout << "\nВсе студенты:" << std::endl;
    std::cout << "-------------" << std::endl;

    for (int i = 0; i < size; ++i) {
        std::cout << "Студент #" << (i + 1) << ":" << std::endl;
        students[i]->output();
        std::cout << "-----------------------" << std::endl;
    }
}

StudentContainer& StudentContainer::operator=(const StudentContainer& other) {
    if (this == &other) return *this;

    freeMemory();

    size = other.size;
    capacity = other.capacity;
    students = new STUDENT*[capacity];

    for (int i = 0; i < size; ++i) {
        students[i] = new STUDENT(*other.students[i]);
    }

    return *this;
}
