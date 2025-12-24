#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include <locale>
#include <regex>
#include "STUDENT.h"
#include "StudentContainer.h"
#include "exceptions.h"
#include "utils.h"

void findLinesWithTwoDigitNumbers() {
    std::cout << "\n--- ПОИСК СТРОК С ДВУЗНАЧНЫМИ ЧИСЛАМИ ---" << std::endl;

    char filename[256];
    std::cout << "Введите имя файла для анализа: ";
    std::cin.getline(filename, 256);

    if (filename[0] == '\0') {
        throw InputException("Имя файла не может быть пустым");
    }

    std::ifstream file(filename);
    if (!file.is_open()) {
        throw FileException("Не удалось открыть файл для чтения");
    }

    std::cout << "\nСтроки, содержащие двузначные числа:" << std::endl;
    std::cout << "-----------------------------------" << std::endl;

    bool found = false;
    std::string line;
    int lineNumber = 1;

    while (std::getline(file, line)) {
        // Поиск двузначных чисел с помощью регулярного выражения
        std::regex pattern("\\b[1-9][0-9]\\b");
        if (std::regex_search(line, pattern)) {
            std::cout << "Строка " << lineNumber << ": " << line << std::endl;
            found = true;
        }
        lineNumber++;
    }

    file.close();

    if (!found) {
        std::cout << "В файле нет строк, содержащих двузначные числа" << std::endl;
    }
}

int main() {
    // Настройка локали для русского языка
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "Запуск программы по работе со студентами и анализу текста" << std::endl;
    std::cout << "========================================================" << std::endl;

    StudentContainer container;
    int choice;
    bool exitProgram = false;

    while (!exitProgram) {
        displayMenu();

        try {
            std::cin >> choice;
            clearInputBuffer();

            switch (choice) {
                case 1: { // Добавить студента
                    std::cout << "\n--- ДОБАВЛЕНИЕ СТУДЕНТА ---" << std::endl;
                    STUDENT* student = new STUDENT();
                    student->input();
                    container.addStudent(student);
                    std::cout << "Студент успешно добавлен!" << std::endl;
                    break;
                }
                case 2: { // Удалить студента
                    if (container.getSize() == 0) {
                        std::cout << "\nКонтейнер пуст! Нечего удалять." << std::endl;
                        break;
                    }

                    std::cout << "\n--- УДАЛЕНИЕ СТУДЕНТА ---" << std::endl;
                    container.displayAllStudents();

                    int index;
                    std::cout << "Введите номер студента для удаления (1-" << container.getSize() << "): ";
                    std::cin >> index;
                    clearInputBuffer();

                    if (index < 1 || index > container.getSize()) {
                        throw std::out_of_range("Неверный номер студента. Должно быть от 1 до " +
                                              std::to_string(container.getSize()));
                    }

                    container.removeStudent(index - 1);
                    std::cout << "Студент успешно удален!" << std::endl;
                    break;
                }
                case 3: { // Показать всех студентов
                    std::cout << "\n--- ВСЕ СТУДЕНТЫ ---" << std::endl;
                    container.displayAllStudents();
                    break;
                }
                case 4: { // Отсортировать студентов по среднему баллу
                    std::cout << "\n--- СОРТИРОВКА СТУДЕНТОВ ---" << std::endl;
                    container.sortStudentsByAverageGrade();
                    container.displayAllStudents();
                    break;
                }
                case 5: { // Показать студентов с оценкой 2
                    std::cout << "\n--- СТУДЕНТЫ С ОЦЕНКОЙ 2 ---" << std::endl;
                    container.displayStudentsWithGradeTwo();
                    break;
                }
                case 6: { // Найти строки с двузначными числами в файле
                    try {
                        findLinesWithTwoDigitNumbers();
                    } catch (const std::exception& e) {
                        std::cerr << "\n!!! ОШИБКА: " << e.what() << std::endl;
                    }
                    break;
                }
                case 7: { // Выход
                    std::cout << "\n--- ЗАВЕРШЕНИЕ ПРОГРАММЫ ---" << std::endl;
                    std::cout << "Спасибо за использование программы!" << std::endl;
                    exitProgram = true;
                    break;
                }
                default: {
                    std::cout << "\n!!! Неверный выбор! Введите число от 1 до 7." << std::endl;
                    break;
                }
            }

            // Разделитель между операциями
            if (!exitProgram) {
                std::cout << "\n";
                for (int i = 0; i < 50; i++) std::cout << "-";
                std::cout << "\n";
            }

        } catch (const std::invalid_argument& e) {
            std::cerr << "\n!!! ОШИБКА ВВОДА: " << e.what() << std::endl;
            clearInputBuffer();
        } catch (const std::out_of_range& e) {
            std::cerr << "\n!!! ОШИБКА ИНДЕКСА: " << e.what() << std::endl;
            clearInputBuffer();
        } catch (const std::exception& e) {
            std::cerr << "\n!!! НЕИЗВЕСТНАЯ ОШИБКА: " << e.what() << std::endl;
            clearInputBuffer();
        } catch (...) {
            std::cerr << "\n!!! КРИТИЧЕСКАЯ ОШИБКА: Произошло непредвиденное исключение!" << std::endl;
            clearInputBuffer();
        }
    }

    // Пауза перед выходом
    pauseBeforeExit();

    return 0;
}
