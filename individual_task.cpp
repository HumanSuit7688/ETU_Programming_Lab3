#include <string>
#include <vector>
#include <algorithm>
#include "individual_task.hpp"

int Levenshtein_distance(const std::string &str1, const std::string &str2) {
    int n = str1.length();
    int m = str2.length();
    std::vector<std::vector<int>> matrix(n+1, std::vector<int>(m+1, 0));
    for (int i = 0; i < n+1; i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j < m+1; j++) {
        matrix[0][j] = j;
    }

    for (int i = 1; i < n + 1; i++) {
        for (int j = 1; j < m + 1; j++) {
            if (str1[i - 1] == str2[j - 1]) {
                matrix[i][j] = matrix[i-1][j-1];
            }
            else {
                matrix[i][j] = std::min({
                    matrix[i-1][j] + 1,
                    matrix[i-1][j-1] + 1,
                    matrix[i][j-1] + 1
                });
            }
        }
    }

    int distance = matrix[n][m];
    return distance;
}