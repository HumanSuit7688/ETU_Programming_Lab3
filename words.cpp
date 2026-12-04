#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cctype>
#include "words.hpp"
#include "base_functions.hpp"


void print_words(const std::vector<std::string> &words) {
    for (const std::string &word : words) {
        std::cout << word << ' ';
    }
    std::cout << '\n';
}


bool is_digit_in_word(const std::string &word) {
    int n = word.length();
    for (int i = 0; i < n; i++) {
        if (is_digit(word[i])) {
            return true;
        }
    }
    return false;
}


bool is_alpha_in_word(const std::string &word) {
    int n = word.length();
    for (int i = 0; i < n; i++) {
        if (is_alpha(word[i])) {
            return true;
        }
    }
    return false;
}


bool is_same_letters(const std::string &word) {
    int n = word.length();
    for (int i = 0; i < n; i++) {
        if (!is_alpha(word[i])) {
            continue;
        }
        int amount_char = count_char_in_str(word, word[i]);
        if (amount_char > 1) {
            return true;
        }
    }
    return false;
}


bool is_char_in_str(const std::string &str, char symbol) {
    for (char c : str) {
        if (c == symbol) {
            return true;
        }
    }
    return false;
}


std::string uppercase_first_letter(std::string word){
    std::stringstream word_oss;
    bool first_letter_found = false;
    
    for (char symbol : word) {
        if (!first_letter_found && is_alpha(symbol)) {
            symbol = std::toupper(symbol);
            first_letter_found = true;
        }
        word_oss << symbol;
    }
    std::string new_word = word_oss.str();
    return new_word;
}


std::string delete_specified_chars(std::string word, const std::string &antipattern) {
    std::stringstream word_oss;
    for (char symbol : word) {
        if(!is_char_in_str(antipattern, symbol)) {
            word_oss << symbol;
        }
    }
    std::string new_word = word_oss.str();
    return new_word;
}


std::string replace_digit_alpha(std::string word) {
    std::stringstream word_oss;
    for (char symbol : word) {
        if(is_digit(symbol) && symbol != '0') {
            char alpha = 'a' + (symbol - '1');
            word_oss << alpha;
        }
        else {
            word_oss << symbol;
        }
    }
    std::string new_word = word_oss.str();
    return new_word;
}


std::string move_digit_to_end(std::string word) {
    std::stringstream word_oss_alpha;
    std::stringstream word_oss_digit;
    for (char symbol : word) {
        if(is_digit(symbol)) {
            word_oss_digit << symbol;
        }
        else {
            word_oss_alpha << symbol;
        }
    }
    std::string alpha = word_oss_alpha.str();
    std::string digit = word_oss_digit.str();
    std::string new_word = alpha + digit;
    return new_word;
}


std::vector<std::string> get_words(const std::string &text) {
    std::vector<std::string> words;
    std::string word;
    int n = text.length();
    std::stringstream word_oss;
    for (int i = 0; i < n; i++) {
        char symbol = text[i];
        if (is_alpha(symbol) || is_digit(symbol)) {
            word_oss << symbol;
        }
        else {
            word = word_oss.str();
            if(!word.empty()) {
                words.push_back(word);
            }
            word_oss.clear();
            word_oss.str("");
        }
    }
    word = word_oss.str();
            if(!word.empty()) {
                words.push_back(word);
            } 
    return words;
}


std::vector<std::string> get_words_sorted(std::vector<std::string> words) {
    int n = words.size();
    for (int i = 1; i < n; i++){
        std::string key = words[i];
        int j = i - 1;
        while(j >= 0 && words[j] > key) {
            words[j + 1] = words[j];
            j--;
        }
        words[j + 1] = key;
    }

    return words;
}


std::vector<std::string> get_words_reverse(const std::vector<std::string> &words) {
    std::vector<std::string> new_words;
    int n = words.size();
    for (int i = n - 1; i >= 0; i--) {
        new_words.push_back(words[i]);
    }
    return new_words;
}


std::vector<std::string> get_words_without_digit(const std::vector<std::string> &words) {
    std::vector<std::string> new_words;
    int n = words.size();
    for (int i = 0; i < n; i++) {
        const std::string &word = words[i];
        if (!is_digit_in_word(word)) {
            new_words.push_back(words[i]);
        }
    }
    return new_words;
}


std::vector<std::string> get_words_same_letters(const std::vector<std::string> &words) {
    std::vector<std::string> new_words;
    int n = words.size();
    for (int i = 0; i < n; i++) {
        const std::string &word = words[i];
        if (!is_alpha_in_word(word)){
            continue;
        }
        if (is_same_letters(word)) {
            new_words.push_back(words[i]);
        }
    }
    return new_words;
}


std::vector<std::string> get_words_first_letter_repeat(const std::vector<std::string> &words) {
    std::vector<std::string> new_words;
    int n = words.size();
    for (int i = 0; i < n; i++) {
        const std::string &word = words[i];
        if (!is_alpha_in_word(word)){
            continue;
        }
        char first_letter;
        for (char c : word) {
            if (is_alpha(c)) {
                first_letter = c;
                break;
            }
        }
        int amount_first_letter = count_char_in_str(word, first_letter);
        if (amount_first_letter > 1) {
            new_words.push_back(words[i]);
        }
    }
    return new_words;
}


void print_words_with_letters_digits_all(const std::vector<std::string> &words) {
    int n = words.size();
    std::stringstream only_alpha;
    std::stringstream only_digit;
    std::stringstream all;
    for (int i = 0; i < n; i++) {
        const std::string &word = words[i];
        if (is_alpha_in_word(word) && !is_digit_in_word(word)) {
            only_alpha << word << ' ';
        }
        else if (!is_alpha_in_word(word) && is_digit_in_word(word)) {
            only_digit << word << ' ';
        }
        else {
            all << word << ' ';
        }
    }
    std::string out_only_alpha = only_alpha.str();
    std::string out_only_digit = only_digit.str();
    std::string out_all = all.str();
    std::cout << "Только буквы: " << out_only_alpha << '\n' << "Только цифры: " << out_only_digit << '\n' << "И то и то: " << out_all << '\n';
}


void print_len_words(const std::vector<std::string> &words) {
    int n = words.size();
    for (int i = 0; i < n; i++) {
        const std::string &word = words[i];
        int len = word.length();
        std::cout << len << ' ';
    }
    std::cout << '\n';
}


void print_words_vertically(const std::vector<std::string> &words) {
    for (const std::string &word : words) {
        for (char symbol : word) {
            std::cout << symbol << '\n';
        }
        std::cout << '\n';
    }
}


void print_words_columns(const std::vector<std::string> &words) {
    int n = words.size();
    int columns = (n <= 20 ? 2 : 3);
    int size_column = n / columns;
    int additional = n % columns;

    int first_end = size_column + (additional > 0 ? 1 : 0);
    int second_end = first_end + size_column + (additional > 1 ? 1 : 0);

    std::string::size_type width = 0;
    for (const std::string &word : words) {
        if (word.length() > width) {
            width = word.length();
        }
    }

    int i = 0;
    int j = first_end;
    int k = second_end;

    while (i < first_end || j < second_end || k < n) {
        if (i < first_end) {
            std::cout << std::string(width - words[i].length(), ' ') << words[i];
            i++;
        }
        if (j < second_end) {
            std::cout << "  " << std::string(width - words[j].length(), ' ') << words[j];
            j++;
        }
        if (k < n) {
            std::cout << "  " << std::string(width - words[k].length(), ' ') << words[k];
            k++;
        }
        std::cout << '\n';
    }
}


std::vector<std::string> get_replaced_first_letter_to_uppercase(std::vector<std::string> words) {
    int n = words.size();
    for (int i = 0; i < n; i++) {
        words[i] = uppercase_first_letter(words[i]);
    }
    return words;
}


std::vector<std::string> get_deleted_specified_chars_from_words(std::vector<std::string> words, const std::string &antipattern) {
    int n = words.size();
    for (int i = 0; i < n; i++) {
        words[i] = delete_specified_chars(words[i], antipattern);
    }
    return words;
}


std::vector<std::string> get_replaced_digit_alpha(std::vector<std::string> words) {
    int n = words.size();
    for (int i = 0; i < n; i++) {
        words[i] = replace_digit_alpha(words[i]);
    }
    return words;
}


std::vector<std::string> get_moved_digit_to_end(std::vector<std::string> words) {
    int n = words.size();
    for (int i = 0; i < n; i++) {
        words[i] = move_digit_to_end(words[i]);
    }
    return words;
}
