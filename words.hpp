#pragma once
#include <string>
#include <vector>

bool is_digit_in_word(const std::string &word);
bool is_alpha_in_word(const std::string &word);
bool is_same_letters(const std::string &word);

std::vector<std::string> get_words(const std::string &text);
std::vector<std::string> get_words_sorted(std::vector<std::string> words);
std::vector<std::string> get_words_reverse(const std::vector<std::string> &words);
std::vector<std::string> get_words_without_digit(const std::vector<std::string> &words);
std::vector<std::string> get_words_same_letters(const std::vector<std::string> &words);
std::vector<std::string> get_words_first_letter_repeat(const std::vector<std::string> &words);

void print_words(const std::vector<std::string> &words);
void print_words_with_letters_digits_all(const std::vector<std::string> &words);

void print_len_words(const std::vector<std::string> &words);
void print_words_vertically(const std::vector<std::string> &words);
void print_words_columns(const std::vector<std::string> &words);

std::vector<std::string> get_replaced_first_letter_to_uppercase(std::vector<std::string> words);
std::vector<std::string> get_deleted_specified_chars_from_words(std::vector<std::string> words, const std::string &antipattern);
std::vector<std::string> get_replaced_digit_alpha(std::vector<std::string> words);
std::vector<std::string> get_moved_digit_to_end(std::vector<std::string> words);
