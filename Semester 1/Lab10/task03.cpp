#include <iostream>
#include <vector>

int main() {
    int n = 0;
    int m = 0;
    std::cout << "n (строки), m (столбцы) = ";
    std::cin >> n >> m;

    std::vector<std::vector<int>> matrix;
    for (int i = 0; i < n; ++i) {
        std::vector<int> row; 
        for (int j = 0; j < m; ++j) {
            int value = 0;
            std::cout << "Элемент (" << i << ", " << j << "): ";
            std::cin >> value;
            row.push_back(value);
        }
        matrix.push_back(row);
    }

    int minCount = n + 1;
    int bestColumn = 0;
    for (int j = 0; j < m; ++j) {
        int count = 0;
        for (int i = 0; i < n; ++i) {
            if (std::abs(matrix[i][j]) % 10 == 3) {
                count += 1;
            }
        }
        if (count < minCount) {
            minCount = count;
            bestColumn = j;
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (j != bestColumn) {
                matrix[i][j] = -17;
            }
        }
    }

    std::cout << "\nРезультат:" << std::endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            std::cout << matrix[i][j] << "\t";
        }
        std::cout << std::endl;
    }

    return 0;
}