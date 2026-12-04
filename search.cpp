#include <string>
#include <vector>
#include <cmath>
#include "search.hpp"


std::vector<int> naive_search(const std::string &text, const std::string &pattern) {
    if (pattern.empty()) {
        return {};
    }

    std::vector<int> results;
    int n = text.length();
    int m = pattern.length();

    for (int i = 0; i <= n - m; i++) {
        int j;
        for (j = 0; j < m; ++j) {
            if (text[i + j] != pattern[j]) {
                break;
            }
        }
    
        if (j == m) {
            results.push_back(i);
        }
    }
    return results;
}


std::vector<int> build_pi_func(const std::string &pattern){
    int m = pattern.length();
    std::vector<int> pi(m, 0);
    int j = 0;
    for(int i = 1; i < m; i++) {
        while(j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }

        if (pattern[i] == pattern[j]) {
            j++;
        }

        pi[i] = j;
    }
    return pi;
}


std::vector<int> KMP_search(const std::string &text, const std::string &pattern) {
    if (pattern.empty()) {
        return {};
    }

    std::vector<int> result;
    int n = text.length();
    int m = pattern.length();
    std::vector<int> pi = build_pi_func(pattern);
    int i = 0, j = 0;

    while(i < n) {
        if (text[i] == pattern[j]) {
            i++;
            j++;
        }

        if (j == m) {
            result.push_back(i - j);
            j = pi[j - 1];
        }
        else if (i < n && pattern[j] != text[i]) {
            if (j != 0) {
                j = pi[j - 1];
            }
            else {
                i++;
            }
        }
    }
    return result;
}


std::vector<int> build_shift_table(const std::string &pattern){
    int m = pattern.length();
    std::vector<int> table(256, -1);
    for (int i = 0; i < m; i++) {
        table[(unsigned char)pattern[i]] = i;
    }
    return table;
}


std::vector<int> BM_search(const std::string &text, const std::string &pattern) {
    if (pattern.empty()) {
        return {};
    }

    std::vector<int> result;
    int n = text.length();
    int m = pattern.length();
    std::vector<int> shift_table = build_shift_table(pattern);

    int i = 0;
    int j = m - 1;
    while(i <= n - m) {
        if (text[i + j] != pattern[j]) {
            int shift = std::max(j - shift_table[(unsigned char)text[i+j]], 1);
            i += shift;
            j = m -1;
        }
        else {
            j--;
        }

        if (j < 0) {
            result.push_back(i);
            j = m - 1;
            i += 1;
        }
    }
    return result;
}
