#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// ---------- Завдання 1 ----------
void printArray(const int* a, int n) {
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

// На 5-те місце (індекс 4) ставимо максимум, на 6-те (індекс 5) - мінімум
void rearrange(int* a, int n) {
    if (n < 6) {
        cout << "Масив замалий (потрібно щонайменше 6 елементів)" << endl;
        return;
    }
    int imax = 0;
    for (int i = 1; i < n; i++)
        if (a[i] > a[imax]) imax = i;
    swap(a[imax], a[4]);

    int imin = 0;
    for (int i = 1; i < n; i++)
        if (a[i] < a[imin]) imin = i;
    swap(a[imin], a[5]);
}

// ---------- Завдання 2 ----------
void printMatrix(int** b, int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) cout << b[i][j] << "\t";
        cout << endl;
    }
}

// Обхід за годинниковою стрілкою (спіраль) з b[0][0],
// пошук 4 послідовних елементів обходу з максимальною сумою
void maxFourSpiral(int** b, int n, int m) {
    int total = n * m;
    if (total < 4) {
        cout << "Матриця замала" << endl;
        return;
    }
    int* val = new int[total];
    int* ri = new int[total];
    int* ci = new int[total];
    int k = 0;

    int top = 0, bottom = n - 1, left = 0, right = m - 1;
    while (top <= bottom && left <= right) {
        for (int j = left; j <= right; j++) {
            val[k] = b[top][j]; ri[k] = top; ci[k] = j; k++;
        }
        top++;
        for (int i = top; i <= bottom; i++) {
            val[k] = b[i][right]; ri[k] = i; ci[k] = right; k++;
        }
        right--;
        if (top <= bottom) {
            for (int j = right; j >= left; j--) {
                val[k] = b[bottom][j]; ri[k] = bottom; ci[k] = j; k++;
            }
            bottom--;
        }
        if (left <= right) {
            for (int i = bottom; i >= top; i--) {
                val[k] = b[i][left]; ri[k] = i; ci[k] = left; k++;
            }
            left++;
        }
    }

    int bestSum = val[0] + val[1] + val[2] + val[3];
    int bestStart = 0;
    for (int s = 1; s + 3 < total; s++) {
        int sum = val[s] + val[s + 1] + val[s + 2] + val[s + 3];
        if (sum > bestSum) {
            bestSum = sum;
            bestStart = s;
        }
    }

    cout << "Максимальна сума 4 послідовних елементів: " << bestSum << endl;
    cout << "Елементи: ";
    for (int t = 0; t < 4; t++)
        cout << "b[" << ri[bestStart + t] << "][" << ci[bestStart + t] << "]="
             << val[bestStart + t] << " ";
    cout << endl;

    delete[] val;
    delete[] ri;
    delete[] ci;
}

int main() {
    srand(time(0));

    // ===== Завдання 1: статичний масив =====
    cout << "=== Завдання 1 (статичний масив) ===" << endl;
    const int N = 10;
    int a[N];
    for (int i = 0; i < N; i++) a[i] = rand() % 201 - 100;
    cout << "Початковий: ";
    printArray(a, N);
    rearrange(a, N);
    cout << "Перетворений: ";
    printArray(a, N);

    // ===== Завдання 1: динамічний масив =====
    cout << "\n=== Завдання 1 (динамічний масив) ===" << endl;
    int n = 12;
    int* d = new int[n];
    for (int i = 0; i < n; i++) d[i] = rand() % 201 - 100;
    cout << "Початковий: ";
    printArray(d, n);
    rearrange(d, n);
    cout << "Перетворений: ";
    printArray(d, n);
    delete[] d;

    // ===== Завдання 2: статична матриця =====
    cout << "\n=== Завдання 2 (статична матриця) ===" << endl;
    const int R = 5, C = 6;
    int bs[R][C];
    int* rows[R];                       // масив вказівок на рядки
    for (int i = 0; i < R; i++) {
        rows[i] = bs[i];
        for (int j = 0; j < C; j++) bs[i][j] = rand() % 201 - 100;
    }
    printMatrix(rows, R, C);
    maxFourSpiral(rows, R, C);

    // ===== Завдання 2: динамічна матриця =====
    cout << "\n=== Завдання 2 (динамічна матриця) ===" << endl;
    int rn = 4, cm = 5;
    int** bd = new int*[rn];
    for (int i = 0; i < rn; i++) {
        bd[i] = new int[cm];
        for (int j = 0; j < cm; j++) bd[i][j] = rand() % 201 - 100;
    }
    printMatrix(bd, rn, cm);
    maxFourSpiral(bd, rn, cm);
    for (int i = 0; i < rn; i++) delete[] bd[i];
    delete[] bd;

    return 0;
}