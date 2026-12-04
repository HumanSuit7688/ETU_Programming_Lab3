#include <iostream>
#include <string>
#include <limits>
#include <chrono>
#include <vector>
#include "string_utils.hpp"
#include "words.hpp"
#include "search.hpp"
#include "individual_task.hpp"

using std::cout;
using std::string;


constexpr int SEARCH_REPETITIONS = 1000;


void edit_menu(string &text) {
    int choice = -1;
    std::cout << "\n===== Редактирование =====\n"
              << "1 - Удалить лишние пробелы\n"
              << "2 - Удалить лишние знаки препинания\n"
              << "3 - Исправить регистр букв\n"
              << "0 - Выйти\n";

    while (true) {
        std::cout << "\nКоманда: ";
        
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: введите номер пункта меню.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                delete_extra_spaces(text);
                std::cout << "Лишние пробелы удалены\n";
                break;
            }
            case 2: {
                delete_extra_signs(text);
                std::cout << "Лишние знаки удалены\n";
                break;
            }
            case 3: {
                normalize_case(text);
                std::cout << "Регистры исправлены\n";
                break;
            }
            case 0: {
                return;
            }
            default: {
                std::cout << "Такого пункта меню нет\n";
                break;
            }

        }
    
    }
}


void selection_words_menu(const string &text) {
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

    while (true) {
        std::cout << "\nКоманда: ";
        
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: введите номер пункта меню.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                std::cout << "Слова в обратном порядке:\n";
                std::vector<std::string> new_words = get_words_reverse(words);
                print_words(new_words);
                break;
            }
            case 2: {
                std::cout << "Слова в алфавитном порядке\n";
                std::vector<std::string> new_words = get_words_sorted(words);
                print_words(new_words);
                break;
            }
            case 3: {
                std::cout << "Слова без цифр\n";
                std::vector<std::string> new_words = get_words_without_digit(words);
                print_words(new_words);
                break;
            }
            case 4: {
                std::cout << "Слова, в которых есть одинаковые буквы\n";
                std::vector<std::string> new_words = get_words_same_letters(words);
                print_words(new_words);
                break;
            }
            case 5: {
                std::cout << "Слова, в которых первая буква повторяется\n";
                std::vector<std::string> new_words = get_words_first_letter_repeat(words);
                print_words(new_words);
                break;
            }
            case 6: {
                std::cout << "Слова, в которых: только буквы >> только цифры >> вместе\n";
                print_words_with_letters_digits_all(words);
                break;
            }
            case 0: {
                return;
            }
            default: {
                std::cout << "Такого пункта меню нет\n";
                break;
            }

        }
    }
}


void transformation_word_menu(const string &text){
    int choice = -1;
    std::vector<std::string> words = get_words(text);

    std::cout << "\n===== Преобразования слов =====\n"
              << "1 - Заменить во всех словах первую букву на прописную\n"
              << "2 - Вывести количество символов в каждом слове\n"
              << "3 - Удалить из всех слов заданный пользователем набор букв и (или) цифр\n"
              << "4 - Заменить во всех словах цифры на буквы латинского алфавита\n"
              << "5 - Переместить все цифры, содержащиеся в словах, в конец слов\n"
              << "6 - Вывести все слова исходной последовательности вертикально\n"
              << "7 - Вывести все слова последовательности в две или три колонки\n"
              << "0 - Выйти\n";

    while (true) {
        std::cout << "\nКоманда: ";
        
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: введите номер пункта меню.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                std::cout << "Первая буква прописная:\n";
                std::vector<std::string> new_words = get_replaced_first_letter_to_uppercase(words);
                print_words(new_words);
                break;
            }
            case 2: {
                std::cout << "Количество символов в каждом слове:\n";
                print_len_words(words);
                break;
            }
            case 3: {
                std::cout << "Введите набор удаляемых символов (без пробелов):\n";
                std::string antipattern;
                std::cin >> antipattern;
                std::vector<std::string> new_words = get_deleted_specified_chars_from_words(words, antipattern);
                print_words(new_words);
                break;
            }
            case 4: {
                std::cout << "Цифры сменены на буквы:\n";
                std::vector<std::string> new_words = get_replaced_digit_alpha(words);
                print_words(new_words);
                break;
            }
            case 5: {
                std::cout << "Цифры перемещены в конец:\n";
                std::vector<std::string> new_words = get_moved_digit_to_end(words);
                print_words(new_words);
                break;
            }
            case 6: {
                print_words_vertically(words);
                break;
            }
            case 7: {
                print_words_columns(words);
                break;
            }
            case 0: {
                return;
            }
            default: {
                std::cout << "Такого пункта меню нет\n";
                break;
            }

        }
    }
}


void search_menu(const std::string &text, const std::string &pattern) {
    std::vector<int> find_id;
    int choice = -1;
    std::cout << "\n===== Поиск подстроки =====\n"
              << "1 - Наивный поиск\n"
              << "2 - Алгоритм Кнута-Морриса-Пратта\n"
              << "3 - Алгоритм Бойера-Мура\n"
              << "0 - Выйти\n";
    
    while (true) {
        std::cout << "\nКоманда: ";
        
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: введите номер пункта меню.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                const auto start_naive = std::chrono::steady_clock::now();
                for (int i = 0; i < SEARCH_REPETITIONS; i++) {
                    find_id = naive_search(text, pattern);
                }
                const auto end_naive = std::chrono::steady_clock::now();
                const std::chrono::duration<double, std::micro> elapsed_naive = end_naive - start_naive;

                std::cout << "Среднее время (Наивный поиск): "
                          << elapsed_naive.count() / SEARCH_REPETITIONS
                          << " microseconds\n";

                break;
            }
            case 2: {
                const auto start_KMP = std::chrono::steady_clock::now();
                for (int i = 0; i < SEARCH_REPETITIONS; i++) {
                    find_id = KMP_search(text, pattern);
                }
                const auto end_KMP = std::chrono::steady_clock::now();
                const std::chrono::duration<double, std::micro> elapsed_KMP = end_KMP - start_KMP;

                std::cout << "Среднее время (Алгоритм Кнута-Морриса-Пратта): "
                          << elapsed_KMP.count() / SEARCH_REPETITIONS
                          << " microseconds\n";

                break;
            }
            case 3: {
                const auto start_BM = std::chrono::steady_clock::now();
                for (int i = 0; i < SEARCH_REPETITIONS; i++) {
                    find_id = BM_search(text, pattern);
                }
                const auto end_BM = std::chrono::steady_clock::now();
                const std::chrono::duration<double, std::micro> elapsed_BM = end_BM - start_BM;

                std::cout << "Среднее время (Алгоритм Бойера-Мура): "
                          << elapsed_BM.count() / SEARCH_REPETITIONS
                          << " microseconds\n";

                break;
            }
            case 0: {
                return;
            }
            default:{
                std::cout << "Такого пункта меню нет.\n";
                continue;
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
              << "1 - Ввести строку вручную\n"
              << "2 - Ввести строку из файла\n"
              << "3 - Вывести строку\n"
              << "4 - Редактирование входного текста\n"
              << "5 - Выборка слов\n"
              << "6 - Преобразование слов\n"
              << "7 - Поиск подстроки\n"
              << "8 - Индивидуальное задание (расстояние Левенштейна)\n"
              << "9 - Замерить поиск на произвольном тексте\n"
              << "0 - Выйти\n";
}


void search_with_input_pattern(const std::string &text) {
    std::string pattern;
    std::cout << "Введите подстроку:\n";
    if (!std::getline(std::cin, pattern) || pattern.empty()) {
        std::cout << "Ошибка: пустая подстрока\n";
        return;
    }
    search_menu(text, pattern);
    print_main_menu();
}


int main() {
    setlocale(LC_ALL, "");
    std::string text;
    int choice = -1;
    bool string_initialized = false;

    print_main_menu();

    while (true) {
        std::cout << "\nКоманда: ";

        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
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
                if(string_initialized) {
                    transformation_word_menu(text);
                    print_main_menu();
                }
                else {
                    std::cout << "Ошибка: строка ещё не создана\n";
                }
                break;
            }
            case 7: {
                if(string_initialized) {
                    search_with_input_pattern(text);
                }
                else {
                    std::cout << "Ошибка: строка ещё не создана\n";
                }
                break;
            }
            case 8: {
                std::string str1;
                std::string str2;
                std::cout << "Введите два слова через пробел:\n";
                if (std::cin >> str1 >> str2) {
                    int distance = Levenshtein_distance(str1, str2);
                    cout << "Расстояние Левенштейна: " << distance << '\n';
                }
                else {
                    std::cout << "Ошибка: не удалось прочитать два слова.\n";
                }
                break;
            }
            case 9: {
                std::string benchmark_text;
                if (input_string_manual(benchmark_text, false)) {
                    search_with_input_pattern(benchmark_text);
                }
                break;
            }
            case 0:{
                std::cout << "Завершение программы";
                return 0;
            }
            default: {
                std::cout << "Такого пункта меню нет.\n";
                break;
            }

        }
    }
    
}
