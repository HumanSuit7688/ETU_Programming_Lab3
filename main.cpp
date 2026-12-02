#include <iostream>
#include <string>
#include <limits>
#include "input_string.hpp"
#include "edit_string.hpp"


void edit_menu(string &text) {
    int choice = -1;
    std::cout << "\n===== Редактирование =====\n"
              << "1 - Удалить лишние пробелы\n"
              << "2 - Удалить лишние знаки препинания\n"
              << "3 - Исправить регистр букв\n"
              << "0 - Выйти\n";

    while(choice != 0) {
        std::cout << "\nКоманда: ";
        
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка: введите номер пункта меню.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                delete_extra_spaces(text);
                std::cout << "Лишнние пробелы удалены\n";
                break;
            }
            case 2: {
                delete_extra_signs(text);
                std::cout << "Лишнние знаки удалены\n";
                break;
            }
            case 3: {
                normalize_case(text);
                std::cout << "Регистры исправлены\n";
                break;
            }
            case 0: {
                break;
            }
            default: {
                std::cout << "Такого пункта меню нет\n";
                break;
            }

        }
    
    }
}


void print_main_menu() {
    std::cout << "\n===== Главное меню =====\n"
              << "1 - Вввести строку вручную\n"
              << "2 - Ввести строку из файла\n"
              << "3 - Вывести строку\n"
              << "4 - Редактирование входного текста\n"
              << "5 - Выборка слов\n"
              << "6 - Преобразование слов\n"
              << "7 - Поиск подстроки\n"
              << "8 - Индивидуальное задание\n"
              << "0 - Выйти\n";
}


int main() {
    setlocale(LC_ALL, "");
    std::string text;
    int choice = -1;
    bool string_initialized = false;

    print_main_menu();

    while(choice != 0) {
        std::cout << "\nКоманда: ";

        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка: введите номер пункта меню.\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch(choice) {
            case 1: {
                if (input_string_manual(text)) {
                    string_initialized = true;
                }               
                break;
            }
            case 2: {
                if (input_string_file(text)) {
                    string_initialized = true;
                }
                break;
            }
            case 3: {
                if (text.empty()) {
                    std::cout << "Ошибка: строка ещё не создана\n";
                    continue;
                }
                std::cout << text << '\n';
                break;
            }
            case 4: {
                if(string_initialized) {
                    edit_menu(text);
                    print_main_menu();
                }
                else {
                    std::cout << "Ошибка: строка ещё не создана\n";
                }
                break;
            }
            case 0:{
                std::cout << "Завершение программы";
                break;
            }
            default: {
                std::cout << "Такого пункта меню нет.\n";
                break;
            }

        }
    }
    
}
