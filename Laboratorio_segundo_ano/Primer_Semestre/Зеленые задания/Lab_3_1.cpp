#include <iostream>
#include <cstdlib>
using namespace std;

class Array
{
    int *data;
    int size;

public:
    Array(int n = 0);      // массив из n нулей
    Array(const Array &a); // конструктор копирования
    ~Array() { delete[] data; }

    int getSize() { return size; }
    int &operator[](int i); // с проверкой индекса
    Array &operator=(const Array &a);
    bool operator==(const Array &a);
    bool operator!=(const Array &a) { return !(*this == a); }

    void Input();
    void Output();
    void FillRandom(int maxVal); // нужно для задания 3.4
    bool isSorted();             // нужно для задания 3.4
};

Array::Array(int n)
{
    if (n < 0)
        n = 0;
    size = n;
    data = new int[size > 0 ? size : 1];
    for (int i = 0; i < size; i++)
        data[i] = 0;
}

Array::Array(const Array &a)
{
    size = a.size;
    data = new int[size > 0 ? size : 1];
    for (int i = 0; i < size; i++)
        data[i] = a.data[i];
}

int &Array::operator[](int i)
{
    if (i < 0 || i >= size)
    {
        cout << "Индекс за пределами массива" << endl;
        exit(1);
    }
    return data[i];
}

Array &Array::operator=(const Array &a)
{
    if (this == &a)
        return *this;
    delete[] data;
    size = a.size;
    data = new int[size > 0 ? size : 1];
    for (int i = 0; i < size; i++)
        data[i] = a.data[i];
    return *this;
}

bool Array::operator==(const Array &a)
{
    if (size != a.size)
        return false;
    for (int i = 0; i < size; i++)
        if (data[i] != a.data[i])
            return false;
    return true;
}

void Array::Input()
{
    for (int i = 0; i < size; i++)
        cin >> data[i];
}

void Array::Output()
{
    for (int i = 0; i < size; i++)
        cout << data[i] << " ";
    cout << endl;
}

void Array::FillRandom(int maxVal)
{
    for (int i = 0; i < size; i++)
        data[i] = rand() % maxVal;
}

bool Array::isSorted()
{
    for (int i = 0; i + 1 < size; i++)
        if (data[i] > data[i + 1])
            return false;
    return true;
}

int main()
{
    int n;
    cout << "Размер массива: ";
    cin >> n;
    Array a(n);
    cout << "Введите " << n << " элементов: ";
    a.Input();

    cout << "a = ";
    a.Output();
    Array b = a; // конструктор копирования
    b[0] = 100;
    cout << "b = ";
    b.Output();
    cout << "a == b: " << (a == b) << ",  a != b: " << (a != b) << endl;
    b = a; // operator =
    cout << "после b = a, a == b: " << (a == b) << endl;
    cout << "a отсортирован? " << a.isSorted() << endl;

    Array big(100000);
    big.FillRandom(1000);
    cout << "big (100000 элементов) отсортирован? " << big.isSorted() << endl;
    return 0;
}