#include <iostream>
#include <vector>
#include <windows.h>

void addColumn(std::vector<std::vector<int>>& matrix, const std::vector<int>& column, int position) {
    int rows = matrix.size();

    if (rows == 0 || column.size() != rows) {
        std::cerr << "Ошибка: неверная длина столбца." << std::endl;
        return;
    }
    if (position < 0 || position > matrix[0].size()) {
        std::cerr << "Ошибка: некорректная позиция вставки." << std::endl;
        return;
    }

    for (int i = 0; i < rows; ++i) {
        matrix[i].insert(matrix[i].begin() + position, column[i]);
    }
}

void removeColumn(std::vector<std::vector<int>>& matrix, int colIndex) {
    if (matrix.empty() || colIndex < 0 || colIndex >= matrix[0].size()) {
        std::cerr << "Ошибка: неверный индекс столбца." << std::endl;
        return;
    }

    for (auto& row : matrix) {
        row.erase(row.begin() + colIndex);
    }
}

void shiftRows(std::vector<std::vector<int>>& matrix, int shift, bool right) {
    int cols = matrix[0].size();
    shift = (shift % cols + cols) % cols;

    for (auto& row : matrix) {
        std::vector<int> newRow(cols);
        for (int j = 0; j < cols; ++j) {
            int newIndex = right ? (j + shift) % cols : (j - shift + cols) % cols;
            newRow[newIndex] = row[j];
        }
        row = newRow;
    }
}

void shiftColumns(std::vector<std::vector<int>>& matrix, int shift, bool down) {
    int rows = matrix.size();
    shift = (shift % rows + rows) % rows;
    std::vector newMatrix(rows, std::vector<int>(matrix[0].size()));

    for (int i = 0; i < rows; ++i) {
        int newIndex = down ? (i + shift) % rows : (i - shift + rows) % rows;
        newMatrix[newIndex] = matrix[i];
    }

    matrix = newMatrix;
}

void printMatrix(const std::vector<std::vector<int>>& matrix) {
    for (auto& row : matrix) {
        for (int i : row)
            std::cout << i << "\t";
        std::cout << std::endl;
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    std::vector<std::vector<int>> matrix = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    std::vector<int> newCol = {10, 11, 12};

    std::cout << "Исходная матрица:" << std::endl;
    printMatrix(matrix);

    addColumn(matrix, newCol, 3);

    std::cout << std::endl << "После добавления столбца:" << std::endl;
    printMatrix(matrix);

    removeColumn(matrix, 0);

    std::cout << std::endl << "После удаления 1-го столбца:" << std::endl;
    printMatrix(matrix);

    shiftRows(matrix, 1, true);
    std::cout << std::endl << "После сдвига строк вправо:" << std::endl;
    printMatrix(matrix);

    shiftColumns(matrix, 1, true);
    std::cout << std::endl << "После сдвига столбцов вниз:" << std::endl;
    printMatrix(matrix);
}