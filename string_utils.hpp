#pragma once
#include <string>

bool input_string_manual(std::string &text, bool validate_format = true);

bool input_string_file(std::string &text);

void delete_extra_spaces(std::string &text);

void delete_extra_signs(std::string &text);

void normalize_case(std::string &text);
