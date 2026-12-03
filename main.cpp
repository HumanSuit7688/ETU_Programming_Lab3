#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include "input_string.hpp"
#include "edit_string.hpp"
#include "words.hpp"
#include "search.hpp"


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


void selection_words_menu(string text) {
    int choice = -1;
    std::vector<std::string> words = get_words(text);

    std::cout << "\n===== Выборка слов =====\n"
              << "1 - Слова в обратном порядке\n"
              << "2 - Слова в алфавитном порядке\n"
              << "3 - Слова без цифр\n"
              << "4 - Слова, в которых есть одинаковые буквы\n"
              << "5 - Слова, в которых первая буква повторяется\n"
              << "6 - Слова, в которых: только буквы >> только цифры >> вместе\n"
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
                std::cout << "Слова в обратном порядке:\n";
                print_words_reverse(words);
                break;
            }
            case 2: {
                std::cout << "Слова в алфавитном порядке\n";
                print_words_alphabet(words);
                break;
            }
            case 3: {
                std::cout << "Слова без цифр\n";
                print_words_without_digit(words);
                break;
            }
            case 4: {
                std::cout << "Слова, в которых есть одинаковые буквы\n";
                print_words_same_letters(words);
                break;
            }
            case 5: {
                std::cout << "Слова, в которых первая буква повторяется\n";
                print_words_first_letter_repeat(words);
                break;
            }
            case 6: {
                std::cout << "Слова, в которых: только буквы >> только цифры >> вместе\n";
                print_words_with_letters_digits_all(words);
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


void search_menu(string text, string pattern) {
    std::vector<int> find_id;
    int choice = -1;
    std::cout << "\n===== Поиск подстроки =====\n"
              << "1 - Наивный поиск\n"
              << "2 - Алгоритм Кнута-Морриса-Пратта\n"
              << "3 - Алгоритм Бойера-Мура\n"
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
                find_id = naive_search(text, pattern);
                break;
            }
            case 2: {
                find_id = KMP_search(text, pattern);
                break;
            }
            case 3: {
                find_id = BM_search(text, pattern);
                break;
            }
            case 0: {
                break;
            }
            default:{
                std::cout << "Такого пункта меню нет.\n";
                break;
            }
        }
        if (!find_id.empty()) {
            std::cout << "Найденные позиции подстроки:\n";
            for(int id : find_id) {
                std::cout << id << ' ';
            }
            std::cout << '\n';
        }
        else {
            std::cout << "Подстрока не найдена\n";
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
            case 5: {
                if(string_initialized) {
                    selection_words_menu(text);
                    print_main_menu();
                }
                else {
                    std::cout << "Ошибка: строка ещё не создана\n";
                }
                break;
            }
            case 6: {
                break;
            }
            case 7: {
                if(string_initialized) {
                    std::string pattern;
                    std::cout << "Введите подстроку:\n";
                    std::getline(std::cin, pattern);
                    if (!pattern.empty()) {
                        search_menu(text, pattern);
                        print_main_menu();
                    }
                    else {
                        std::cout << "Ошибка: пустая подстрока\n";
                    }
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
