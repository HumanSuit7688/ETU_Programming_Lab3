#include <string>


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

int count_char_in_str(std::string text, char target) {
    int n = text.length();
    int amount = 0;
    for (int i = 0; i < n; i++) {
        if(text[i] == target) {
            amount++;
        }
    }
    return amount;
}