#include <iostream>
using namespace std;

// Алгоритм Дейкстры поиска следующей перестановки.
// P[0..n-1] - перестановка. Возвращает false, если P - последняя.
bool NextPermutation(int *P, int n)
{
    // 1. Находим максимальное i, что P[i] < P[i+1]
    int i = -1;
    for (int k = 0; k < n - 1; k++)
        if (P[k] < P[k + 1])
            i = k;
    if (i == -1)
        return false; // следующей перестановки нет

    // 2. Находим максимальное j > i, что P[i] < P[j]
    int j = -1;
    for (int k = i + 1; k < n; k++)
        if (P[i] < P[k])
            j = k;

    // 3. Меняем P[i] и P[j]
    int t = P[i];
    P[i] = P[j];
    P[j] = t;

    // 4. Хвост (с i+1 до конца) переворачиваем: он убывающий, станет возрастающим
    for (int l = i + 1, r = n - 1; l < r; l++, r--)
    {
        t = P[l];
        P[l] = P[r];
        P[r] = t;
    }
    return true;
}

void Print(int *P, int n)
{
    for (int i = 0; i < n; i++)
        cout << P[i] << " ";
    cout << endl;
}

int main()
{
    int n;
    cout << "n = ";
    cin >> n;
    int *P = new int[n];
    cout << "Введите перестановку из " << n << " чисел: ";
    for (int i = 0; i < n; i++)
        cin >> P[i];

    if (NextPermutation(P, n))
    {
        cout << "Следующая: ";
        Print(P, n);
    }
    else
        cout << "Это последняя перестановка" << endl;

    // все перестановки чисел 1..n в лексикографическом порядке
    for (int i = 0; i < n; i++)
        P[i] = i + 1;
    cout << "Все перестановки 1.." << n << ":" << endl;
    int count = 0;
    do
    {
        Print(P, n);
        count++;
    } while (NextPermutation(P, n));
    cout << "Всего: " << count << endl;

    delete[] P;
    return 0;
}