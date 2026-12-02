#pragma once
#include <string>
#include <vector>

bool is_digit_in_word(std::string word);
bool is_alpha_in_word(std::string word);
bool is_same_letters(std::string word);

std::vector<std::string> get_words(const std::string text);
std::vector<std::string> get_sorted_words(std::vector<std::string> words);

void print_words_reverse(std::vector<std::string> words);
void print_words_alphabet(std::vector<std::string> words);
void print_words_without_digit(std::vector<std::string> words);
void print_words_same_letters(std::vector<std::string> words);
void print_words_first_letter_repeat(std::vector<std::string> words);
void print_words_with_letters_digits_all(std::vector<std::string> words);

