#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// Часть 1: ЗАДАЧА О РЮКЗАКЕ (3 ПОДХОДА)
// 1. Обычная рекурсия (без мемоизации)
int knapsackRec(const vector<int>& w, const vector<int>& v, int W, int n) {
    if (n == 0 || W == 0) return 0;
    if (w[n - 1] > W) return knapsackRec(w, v, W, n - 1);

    return max(
        knapsackRec(w, v, W, n - 1),
        knapsackRec(w, v, W - w[n - 1], n - 1) + v[n - 1]
    );
}

// 2. Рекурсия с мемоизацией (Top-Down)
int knapsackMemo(const vector<int>& w, const vector<int>& v, int W, int n, vector<vector<int>>& memo) {
    if (n == 0 || W == 0) return 0;
    if (memo[n][W] != -1) return memo[n][W];

    if (w[n - 1] > W) {
        memo[n][W] = knapsackMemo(w, v, W, n - 1, memo);
    }
    else {
        memo[n][W] = max(
            knapsackMemo(w, v, W, n - 1, memo),
            knapsackMemo(w, v, W - w[n - 1], n - 1, memo) + v[n - 1]
        );
    }
    return memo[n][W];
}

// 3. Табличный метод (Bottom-Up, 2D таблица)
void knapsackTabular(const vector<int>& w, const vector<int>& v, int W, int n) {
    // Создаем таблицу (n+1) x (W+1), заполненную нулями
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int c = 1; c <= W; c++) {
            if (w[i - 1] <= c) {
                dp[i][c] = max(dp[i - 1][c], dp[i - 1][c - w[i - 1]] + v[i - 1]);
            }
            else {
                dp[i][c] = dp[i - 1][c];
            }
        }
    }

    // Вывод таблицы ДП для наглядности
    cout << "\nТаблица ДП (Рюкзак):" << endl;
    for (int i = 0; i <= n; i++) {
        for (int c = 0; c <= W; c++) {
            cout << dp[i][c] << "\t";
        }
        cout << endl;
    }
    cout << "Максимальная стоимость: " << dp[n][W] << endl;
}


// Часть 2: LCS (ТАБЛИЧНЫЙ МЕТОД, ТОЛЬКО ДЛИНА)
void lcsTabular(const string& X, const string& Y) {
    int m = X.length();
    int n = Y.length();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    // Вывод таблицы ДП для наглядности
    cout << "\nТаблица ДП (LCS):" << endl;
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            cout << dp[i][j] << "\t";
        }
        cout << endl;
    }
    cout << "Длина LCS: " << dp[m][n] << endl;
}

int main() {
    setlocale(LC_ALL, "Russian");
    cout << " Часть 1: Сравнение подходов для рюкзака " << endl;
    vector<int> weights = { 2, 3, 4, 5 };
    vector<int> values = { 3, 4, 5, 8 };
    int W = 10;
    int n = 4;

    cout << "Рекурсия:   " << knapsackRec(weights, values, W, n) << endl;

    vector<vector<int>> memo(n + 1, vector<int>(W + 1, -1));
    cout << "Мемоизация: " << knapsackMemo(weights, values, W, n, memo) << endl;

    cout << "Табличный метод:" << endl;
    knapsackTabular(weights, values, W, n);

    cout << "\n Часть 2: LCS " << endl;
    string X = "ABCBDAB";
    string Y = "BDCABA";
    lcsTabular(X, Y);

    cout << "\n Часть 3: Применение ДП (Ввод с клавиатуры) " << endl;

    cout << "\n[Рюкзак]" << endl;
    cout << "Введите кол-во предметов и вместимость: ";
    cin >> n >> W;

    weights.resize(n);
    values.resize(n);
    for (int i = 0; i < n; i++) {
        cout << "Предмет " << i << " (вес и ценность): ";
        cin >> weights[i] >> values[i];
    }
    knapsackTabular(weights, values, W, n);

    cout << "\n[LCS]" << endl;
    cout << "Введите две строки: ";
    cin >> X >> Y;
    lcsTabular(X, Y);

    return 0;
}