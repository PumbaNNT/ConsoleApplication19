#include <iostream>
using namespace std;

void addColumn(int**& a, int rows, int& cols, int pos) {
    int** temp = new int* [rows];
    for (int i = 0; i < rows; i++) {
        temp[i] = new int[cols + 1];
        for (int j = 0; j < pos; j++)
            temp[i][j] = a[i][j];
        temp[i][pos] = 0;
        for (int j = pos; j < cols; j++)
            temp[i][j + 1] = a[i][j];
    }
    for (int i = 0; i < rows; i++)
        delete[] a[i];
    delete[] a;
    a = temp;
    cols++;
}





void deleteColumn(int**& a, int rows, int& cols, int pos) {
    int** temp = new int* [rows];
    for (int i = 0; i < rows; i++) {
        temp[i] = new int[cols - 1];
        for (int j = 0; j < pos; j++)
            temp[i][j] = a[i][j];
        for (int j = pos + 1; j < cols; j++)
            temp[i][j - 1] = a[i][j];
    }
    for (int i = 0; i < rows; i++)
        delete[] a[i];
    delete[] a;
    a = temp;
    cols--;
}



void shift(int** a, int rows, int cols, int k, int dir) {
    k %= (dir < 2 ? cols : rows);

    if (dir == 0) {
        for (int i = 0; i < rows; i++) {
            for (int t = 0; t < k; t++) {
                int f = a[i][0];
                for (int j = 0; j < cols - 1; j++)
                    a[i][j] = a[i][j + 1];
                a[i][cols - 1] = f;
            }
        }
    }

    if (dir == 1) {
        for (int i = 0; i < rows; i++) {
            for (int t = 0; t < k; t++) {
                int f = a[i][cols - 1];
                for (int j = cols - 1; j > 0; j--)
                    a[i][j] = a[i][j - 1];
                a[i][0] = f;
            }
        }
    }

    if (dir == 2) {
        for (int t = 0; t < k; t++) {
            for (int j = 0; j < cols; j++) {
                int f = a[0][j];
                for (int i = 0; i < rows - 1; i++)
                    a[i][j] = a[i + 1][j];
                a[rows - 1][j] = f;
            }
        }
    }

    if (dir == 3) {
        for (int t = 0; t < k; t++) {
            for (int j = 0; j < cols; j++) {
                int f = a[rows - 1][j];
                for (int i = rows - 1; i > 0; i--)
                    a[i][j] = a[i - 1][j];
                a[0][j] = f;
            }
        }
    }
}





int main() {
    int rows = 3, cols = 4;

    int** a = new int* [rows];
    for (int i = 0; i < rows; i++) {
        a[i] = new int[cols];
        for (int j = 0; j < cols; j++)
            a[i][j] = i * 10 + j;
    }

    addColumn(a, rows, cols, 2);
    deleteColumn(a, rows, cols, 1);
    shift(a, rows, cols, 2, 1);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << a[i][j] << " ";
        cout << endl;
    }

    for (int i = 0; i < rows; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}
