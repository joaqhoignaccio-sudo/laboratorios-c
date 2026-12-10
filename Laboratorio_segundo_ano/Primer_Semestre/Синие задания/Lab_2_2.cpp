#include <iostream>
#include <cstring>
using namespace std;

// БМ-поиск (Бауэр и Мур) - как на лекции:
// таблица T из 256 элементов, сравнение образца с конца.

// Предтрансляция: T[c] = расстояние от символа c в образце до конца образца
void MakeTable(const char *p, int T[256])
{
    int m = strlen(p);
    for (int c = 0; c < 256; c++)
        T[c] = m; // символа нет в образце -> сдвиг на m
    for (int i = 0; i < m - 1; i++)
        T[(unsigned char)p[i]] = m - 1 - i; // последний повторный символ побеждает
}

// Первое вхождение: возвращает позицию или -1
int BMSearch(const char *s, const char *p)
{
    int n = strlen(s), m = strlen(p);
    if (m == 0 || m > n)
        return -1;
    int T[256];
    MakeTable(p, T);

    int i = m - 1; // позиция в тексте, против последнего символа образца
    while (i < n)
    {
        int k = i, j = m - 1;
        while (j >= 0 && s[k] == p[j])
        {
            j--;
            k--;
        } // сравнение с конца образца
        if (j < 0)
            return i + 1 - m;        // нашли
        i += T[(unsigned char)s[i]]; // сдвиг по таблице
    }
    return -1;
}

// Все вхождения (модификация "самостоятельно"): печатает позиции, возвращает количество
int BMSearchAll(const char *s, const char *p)
{
    int n = strlen(s), m = strlen(p), count = 0;
    if (m == 0 || m > n)
        return 0;
    int T[256];
    MakeTable(p, T);

    int i = m - 1;
    while (i < n)
    {
        int k = i, j = m - 1;
        while (j >= 0 && s[k] == p[j])
        {
            j--;
            k--;
        }
        if (j < 0)
        { // нашли -> запоминаем и ищем дальше
            cout << i + 1 - m << " ";
            count++;
        }
        i += T[(unsigned char)s[i]];
    }
    return count;
}

int main()
{
    char s[1001], p[101];
    cout << "Текст s: ";
    cin.getline(s, 1001);
    cout << "Образец p: ";
    cin.getline(p, 101);

    int pos = BMSearch(s, p);
    if (pos == -1)
        cout << "Вхождения нет" << endl;
    else
        cout << "Первое вхождение с позиции " << pos << endl;

    cout << "Все вхождения: ";
    int c = BMSearchAll(s, p);
    cout << "(всего " << c << ")" << endl;
    return 0;
}