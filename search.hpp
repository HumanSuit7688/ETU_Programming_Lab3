#pragma once

#include <string>
#include <vector>

std::vector<int> naive_search(std::string text, std::string pattern);

std::vector<int> KMP_search(std::string text, std::string pattern);

std::vector<int> BM_search(std::string text, std::string pattern);
