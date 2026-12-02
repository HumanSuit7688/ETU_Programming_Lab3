#include <iostream>
using namespace std;
#include <string>
#include <sstream>
#include "edit_string.hpp"


bool is_alpha(char c) {
    bool check = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    return check;
}

bool is_digit(char c) {
    bool check = c >= '0' && c <= '9';
    return check;
}

bool is_punctuation(char c) {
    return (c == '.' || c == ',' || c == '!' || c == '?' || c == ':' || c == ';');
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
