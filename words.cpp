#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include "words.hpp"
#include "base_functions.hpp"


bool is_digit_in_word(std::string word) {
    int n = word.length();
    for (int i = 0; i < n; i++) {
        if (is_digit(word[i])) {
            return true;
        }
    }
    return false;
}


bool is_alpha_in_word(std::string word) {
    int n = word.length();
    for (int i = 0; i < n; i++) {
        if (is_alpha(word[i])) {
            return true;
        }
    }
    return false;
}


bool is_same_letters(std::string word) {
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


std::vector<std::string> get_words(std::string text) {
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
    return words;
}


std::vector<std::string> get_sorted_words(std::vector<std::string> words) {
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


void print_words_reverse(std::vector<std::string> words) {
    int n = words.size();
    for (int i = n - 1; i >= 0; i--) {
        std::cout << words[i] << ' ';
    }
    std::cout << '\n';
}


void print_words_alphabet(std::vector<std::string> words) {
    std::vector<std::string> sorted_words = get_sorted_words(words);
    int n = sorted_words.size();
    for (int i = 0; i < n; i++) {
        std::cout << sorted_words[i] << ' ';
    }
    std::cout << '\n';
}


void print_words_without_digit(std::vector<std::string> words) {
    int n = words.size();
    for (int i = 0; i < n; i++) {
        std::string word = words[i];
        if (!is_digit_in_word(word)) {
            std::cout << words[i] << ' ';
        }
    }
    std::cout << '\n';
}


void print_words_same_letters(std::vector<std::string> words) {
    int n = words.size();
    for (int i = 0; i < n; i++) {
        std::string word = words[i];
        if (!is_alpha_in_word(word)){
            continue;
        }
        if (is_same_letters(word)) {
            std::cout << words[i] << ' ';
        }
    }
    std::cout << '\n';
}


void print_words_first_letter_repeat(std::vector<std::string> words) {
    int n = words.size();
    for (int i = 0; i < n; i++) {
        std::string word = words[i];
        if (!is_alpha_in_word(word)){
            continue;
        }
        char firts_letter;
        for (char c : word) {
            if (is_alpha(c)) {
                firts_letter = c;
                break;
            }
        }
        int amount_first_letter = count_char_in_str(word, firts_letter);
        if (amount_first_letter > 1) {
            std::cout << words[i] << ' ';
        }
    }
    std::cout << '\n';
}


void print_words_with_letters_digits_all(std::vector<std::string> words) {
    int n = words.size();
    std::stringstream only_alpha;
    std::stringstream only_digit;
    std::stringstream all;
    for (int i = 0; i < n; i++) {
        std::string word = words[i];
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
        std::cout << "Только буквы: " << out_only_alpha << '\n'
                  << "Только цифры: " << out_only_digit << '\n'
                  << "И то и то: " << out_all << '\n';
}