#include "utils.h"
#include <limits>
#include <windows.h>
#include <locale>

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void displayMenu() {
    std::cout << "\n===== МЕНЮ ПРОГРАММЫ =====" << std::endl;
    std::cout << "1. Добавить студента" << std::endl;
    std::cout << "2. Удалить студента" << std::endl;
    std::cout << "3. Показать всех студентов" << std::endl;
    std::cout << "4. Отсортировать студентов по среднему баллу" << std::endl;
    std::cout << "5. Показать студентов с оценкой 2" << std::endl;
    std::cout << "6. Найти строки с двузначными числами в файле" << std::endl;
    std::cout << "7. Выход" << std::endl;
    std::cout << "==========================" << std::endl;
    std::cout << "Выберите действие: ";
}

void pauseBeforeExit() {
    std::cout << "\nНажмите Enter для выхода...";
    clearInputBuffer();
    std::cin.get();
}
