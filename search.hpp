#pragma once

#include <string>
#include <vector>

std::vector<int> naive_search(const std::string &text, const std::string &pattern);

std::vector<int> KMP_search(const std::string &text, const std::string &pattern);

std::vector<int> BM_search(const std::string &text, const std::string &pattern);
