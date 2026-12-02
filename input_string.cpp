#include <iostream>
#include <string>
#include <fstream>
#include "input_string.hpp"

using namespace std;

bool input_string_manual(std::string &text) {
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

bool input_string_file(std::string &text) {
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