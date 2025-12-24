#include "STUDENT.h"
#include <cstring>
#include <iostream>

STUDENT::STUDENT() : groupNumber(0), subjectsCount(0), subjectsCapacity(0) {
    fullName = new char[1];
    fullName[0] = '\0';
    subjects = nullptr;
    grades = nullptr;
    std::cout << "[STUDENT] Вызван конструктор по умолчанию" << std::endl;
}

STUDENT::STUDENT(const char* fullName, int groupNumber, char** subjects, int* grades, int subjectsCount)
    : groupNumber(groupNumber), subjectsCount(subjectsCount), subjectsCapacity(subjectsCount) {
    this->fullName = new char[strlen(fullName) + 1];
    strcpy(this->fullName, fullName);

    this->subjects = new char*[subjectsCount];
    this->grades = new int[subjectsCount];

    for (int i = 0; i < subjectsCount; ++i) {
        this->subjects[i] = new char[strlen(subjects[i]) + 1];
        strcpy(this->subjects[i], subjects[i]);
        this->grades[i] = grades[i];
    }

    std::cout << "[STUDENT] Вызван конструктор с параметрами" << std::endl;
}

STUDENT::STUDENT(const STUDENT& other) {
    copyFrom(other);
    std::cout << "[STUDENT] Вызван конструктор копирования" << std::endl;
}

STUDENT::~STUDENT() {
    freeMemory();
    std::cout << "[STUDENT] Вызван деструктор" << std::endl;
}

void STUDENT::freeMemory() {
    delete[] fullName;

    for (int i = 0; i < subjectsCount; ++i) {
        delete[] subjects[i];
    }

    delete[] subjects;
    delete[] grades;

    fullName = nullptr;
    subjects = nullptr;
    grades = nullptr;
    subjectsCount = 0;
    subjectsCapacity = 0;
}

void STUDENT::copyFrom(const STUDENT& other) {
    fullName = new char[strlen(other.fullName) + 1];
    strcpy(fullName, other.fullName);

    groupNumber = other.groupNumber;
    subjectsCount = other.subjectsCount;
    subjectsCapacity = other.subjectsCapacity;

    subjects = new char*[subjectsCapacity];
    grades = new int[subjectsCapacity];

    for (int i = 0; i < subjectsCount; ++i) {
        subjects[i] = new char[strlen(other.subjects[i]) + 1];
        strcpy(subjects[i], other.subjects[i]);
        grades[i] = other.grades[i];
    }
}

void STUDENT::resizeSubjects() {
    if (subjectsCount >= subjectsCapacity) {
        int newCapacity = subjectsCapacity > 0 ? subjectsCapacity * 2 : 1;
        char** newSubjects = new char*[newCapacity];
        int* newGrades = new int[newCapacity];

        for (int i = 0; i < subjectsCount; ++i) {
            newSubjects[i] = subjects[i];
            newGrades[i] = grades[i];
        }

        delete[] subjects;
        delete[] grades;

        subjects = newSubjects;
        grades = newGrades;
        subjectsCapacity = newCapacity;
    }
}

void STUDENT::input() {
    char buffer[256];

    std::cout << "Введите фамилию и инициалы студента: ";
    std::cin.getline(buffer, 256);
    setFullName(buffer);

    std::cout << "Введите номер группы: ";
    std::cin >> groupNumber;
    std::cin.ignore();

    std::cout << "Сколько предметов ввести? ";
    int count;
    std::cin >> count;
    std::cin.ignore();

    if (count <= 0) {
        throw std::invalid_argument("Количество предметов должно быть больше нуля");
    }

    // Очистка текущих предметов
    for (int i = 0; i < subjectsCount; ++i) {
        delete[] subjects[i];
    }
    delete[] subjects;
    delete[] grades;

    subjects = new char*[count];
    grades = new int[count];
    subjectsCount = count;
    subjectsCapacity = count;

    for (int i = 0; i < count; ++i) {
        std::cout << "Введите название предмета #" << (i + 1) << ": ";
        std::cin.getline(buffer, 256);

        subjects[i] = new char[strlen(buffer) + 1];
        strcpy(subjects[i], buffer);

        std::cout << "Введите оценку по предмету (2-5): ";
        std::cin >> grades[i];
        std::cin.ignore();

        if (grades[i] < 2 || grades[i] > 5) {
            throw std::invalid_argument("Оценка должна быть в диапазоне от 2 до 5");
        }
    }
}

void STUDENT::output() const {
    std::cout << "Студент: " << fullName << std::endl;
    std::cout << "Группа: " << groupNumber << std::endl;
    std::cout << "Предметы и оценки:" << std::endl;

    for (int i = 0; i < subjectsCount; ++i) {
        std::cout << "  " << subjects[i] << ": " << grades[i] << std::endl;
    }

    std::cout << "Средний балл: " << calculateAverageGrade() << std::endl;
}

double STUDENT::calculateAverageGrade() const {
    if (subjectsCount == 0) return 0.0;

    double sum = 0.0;
    for (int i = 0; i < subjectsCount; ++i) {
        sum += grades[i];
    }

    return sum / subjectsCount;
}

bool STUDENT::hasGradeTwo() const {
    for (int i = 0; i < subjectsCount; ++i) {
        if (grades[i] == 2) {
            return true;
        }
    }
    return false;
}

void STUDENT::setFullName(const char* name) {
    delete[] fullName;
    fullName = new char[strlen(name) + 1];
    strcpy(fullName, name);
}

void STUDENT::setGroupNumber(int number) {
    groupNumber = number;
}

STUDENT& STUDENT::operator=(const STUDENT& other) {
    if (this == &other) return *this;

    freeMemory();
    copyFrom(other);

    return *this;
}

std::ostream& operator<<(std::ostream& os, const STUDENT& student) {
    os << student.fullName << " (группа " << student.groupNumber << ")";
    return os;
}

std::istream& operator>>(std::istream& is, STUDENT& student) {
    student.input();
    return is;
}
