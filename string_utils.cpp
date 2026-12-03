#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "string_utils.hpp"
#include "base_functions.hpp"

using namespace std;

bool input_string_manual(string &text) {
    cout << "Введите текст:\n";
    string new_text;
    getline(cin, new_text);
    if (!new_text.empty()) {
        text = new_text;
        return true;
    }
    else {
        cout << "Ошибка: пустая строка\n";
        return false;
    }
}

bool input_string_file(string &text) {
    string new_text;
    string file_name;
    cout << "Введите имя файла (файл должен лежать в одной папке с программой):\n";
    getline(cin, file_name);
    ifstream input_file(file_name);

    if (input_file.is_open()) {
        getline(input_file, new_text);
        if (!new_text.empty()) {
            text = new_text;
            return true;
        }
        else {
            cout << "Ошибка: пустая строка\n";
            return false;
        }
    }
    else {
        cout << "Не удалось открыть файл для чтения!\n";
        return false;
    }
}

void delete_extra_spaces(string &text) {
    ostringstream oss;
    int n = text.length();
    for (int i = 0; i < n; i++) {
        char symbol = text[i];
        if (symbol == ' ') {
            int end = i + 1;
            while (end < n && text[end] == ' ') {
                end++;
            }

            if (i > 0 && end < n && text[end] != '.') {
                oss << ' ';
            }

            i = end - 1;
        }
        else {
            oss << symbol;
        }
    }
    
    string new_text = oss.str();
    text = new_text;
}


void delete_extra_signs(string &text) {
    ostringstream oss;
    int n = text.length();
    for (int i = 0; i < n; i++) {
        char symbol = text[i];
        if (!is_punctuation(symbol)) {
            oss << symbol;
            continue;
        }

        int end = i + 1;
        while (end < n && is_punctuation(text[end])) {
            end++;
        }

        if (end - i == 3 && symbol == '.' && text[i + 1] == '.' && text[i + 2] == '.') {
            oss << "...";
        }
        else {
            oss << symbol;
        }
        i = end - 1;
    }

    string new_text = oss.str();
    text = new_text;
}


void normalize_case(string &text) {
    ostringstream oss;
    bool start_of_word = true;
    bool change_case = false;
    int n = text.length();
    for (int i = 0; i < n; i++) {
        char symbol = text[i];
        bool is_lowercase = symbol >= 'a' && symbol <= 'z';
        bool is_uppercase = symbol >= 'A' && symbol <= 'Z';
        bool is_digit = symbol >= '0' && symbol <= '9';

        if (!is_lowercase && !is_uppercase && !is_digit) {
            start_of_word = true;
        }
        else if (start_of_word) {
            change_case = is_lowercase;
            if (change_case) {
                symbol = toupper(symbol);                ;
            }
            start_of_word = false;
        }
        else if (change_case && is_uppercase) {
            symbol = tolower(symbol);
        }
        oss << symbol;
    }
    string new_text = oss.str();
    text = new_text;
}
