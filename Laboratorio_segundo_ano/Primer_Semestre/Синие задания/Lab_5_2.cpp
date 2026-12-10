#include <iostream>
using namespace std;

const int MAX = 50;

// Топологическая сортировка по матрице смежности a[i][j] = 1, если есть дуга i -> j.
// Идея: вершина без входящих дуг (столбец из нулей) ставится в результат,
// затем она "удаляется" (обнуляем ее строку). Повторяем.
// Если вершин без входящих дуг не осталось, а граф не пуст - есть цикл.
bool TopSort(int a[MAX][MAX], int n, int order[])
{
    bool used[MAX] = {false};
    int cnt = 0;

    while (cnt < n)
    {
        int v = -1;
        for (int j = 0; j < n && v == -1; j++)
        {
            if (used[j])
                continue;
            bool noIn = true; // нет входящих дуг?
            for (int i = 0; i < n; i++)
                if (a[i][j] == 1)
                {
                    noIn = false;
                    break;
                }
            if (noIn)
                v = j;
        }
        if (v == -1)
            return false; // цикл

        order[cnt++] = v;
        used[v] = true;
        for (int j = 0; j < n; j++)
            a[v][j] = 0; // удаляем вершину v
    }
    return true;
}

int main()
{
    int n;
    int a[MAX][MAX];
    cout << "Количество вершин: ";
    cin >> n;
    cout << "Матрица смежности " << n << "x" << n << " (1 - есть дуга i -> j):" << endl;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> a[i][j];

    int order[MAX];
    if (TopSort(a, n, order))
    {
        cout << "Топологический порядок: ";
        for (int i = 0; i < n; i++)
            cout << order[i] + 1 << " ";
        cout << endl;
    }
    else
    {
        cout << "В графе есть цикл - топологическая сортировка невозможна" << endl;
    }
    return 0;
}