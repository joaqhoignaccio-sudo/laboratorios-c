#include <iostream>
#include <cstdlib>
using namespace std;

template <class T>
class Array
{
    T *data;
    int size;

public:
    Array(int n = 0);
    Array(const Array &a);
    ~Array() { delete[] data; }

    int getSize() { return size; }
    T &operator[](int i);
    Array &operator=(const Array &a);
    bool operator==(const Array &a);
    bool operator!=(const Array &a) { return !(*this == a); }

    void Input();
    void Output();
    bool isSorted();
};

template <class T>
Array<T>::Array(int n)
{
    if (n < 0)
        n = 0;
    size = n;
    data = new T[size > 0 ? size : 1];
    for (int i = 0; i < size; i++)
        data[i] = T();
}

template <class T>
Array<T>::Array(const Array &a)
{
    size = a.size;
    data = new T[size > 0 ? size : 1];
    for (int i = 0; i < size; i++)
        data[i] = a.data[i];
}

template <class T>
T &Array<T>::operator[](int i)
{
    if (i < 0 || i >= size)
    {
        cout << "Индекс за пределами массива" << endl;
        exit(1);
    }
    return data[i];
}

template <class T>
Array<T> &Array<T>::operator=(const Array &a)
{
    if (this == &a)
        return *this;
    delete[] data;
    size = a.size;
    data = new T[size > 0 ? size : 1];
    for (int i = 0; i < size; i++)
        data[i] = a.data[i];
    return *this;
}

template <class T>
bool Array<T>::operator==(const Array &a)
{
    if (size != a.size)
        return false;
    for (int i = 0; i < size; i++)
        if (!(data[i] == a.data[i]))
            return false;
    return true;
}

template <class T>
void Array<T>::Input()
{
    for (int i = 0; i < size; i++)
        cin >> data[i];
}

template <class T>
void Array<T>::Output()
{
    for (int i = 0; i < size; i++)
        cout << data[i] << " ";
    cout << endl;
}

template <class T>
bool Array<T>::isSorted()
{
    for (int i = 0; i + 1 < size; i++)
        if (data[i + 1] < data[i])
            return false;
    return true;
}

int main()
{
    Array<int> a(3);
    cout << "Введите 3 целых числа: ";
    a.Input();
    cout << "int:    ";
    a.Output();
    cout << "отсортирован? " << a.isSorted() << endl;

    Array<double> d(3);
    cout << "Введите 3 вещественных числа: ";
    d.Input();
    Array<double> e = d;
    e[1] = 9.5;
    cout << "double: ";
    d.Output();
    cout << "e:      ";
    e.Output();
    cout << "d == e: " << (d == e) << endl;

    Array<char> c(3);
    c[0] = 'a';
    c[1] = 'b';
    c[2] = 'c';
    cout << "char:   ";
    c.Output();
    cout << "отсортирован? " << c.isSorted() << endl;
    return 0;
}