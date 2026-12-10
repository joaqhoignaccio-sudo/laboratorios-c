#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// Класс Array из задания 3.1 + сортировки (3.2) + isSorted и operator == для теста (3.4)
class Array
{
    int *data;
    int size;

    void Swap(int i, int j)
    {
        int t = data[i];
        data[i] = data[j];
        data[j] = t;
    }
    void SiftDown(int root, int n);  // для пирамидальной
    void Quick(int l, int r);        // для Хоара
    void Bit(int l, int r, int bit); // для побитовой
    static int Key(int x, int bit) { return (((unsigned)x ^ 0x80000000u) >> bit) & 1; }

public:
    Array(int n = 0);
    Array(const Array &a);
    ~Array() { delete[] data; }

    int getSize() { return size; }
    int &operator[](int i);
    Array &operator=(const Array &a);
    bool operator==(const Array &a);
    bool operator!=(const Array &a) { return !(*this == a); }

    void Input();
    void Output();
    void FillRandom(int maxVal);
    bool isSorted();

    void ShellSort(); // 3.2.1 Шелла
    void HeapSort();  // 3.2.2 пирамидальная
    void HoareSort(); // 3.2.3 Хоара (быстрая)
    void BitSort();   // 3.2.4 побитовая (поразрядная с обменом)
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

// ---- 3.2.1 Сортировка Шелла: вставки с убывающим шагом h = n/2, n/4, ..., 1
void Array::ShellSort()
{
    for (int h = size / 2; h > 0; h /= 2)
        for (int i = h; i < size; i++)
        {
            int x = data[i], j = i;
            while (j >= h && data[j - h] > x)
            {
                data[j] = data[j - h];
                j -= h;
            }
            data[j] = x;
        }
}

// ---- 3.2.2 Пирамидальная: строим max-пирамиду, затем по одному извлекаем максимум
void Array::SiftDown(int root, int n)
{
    while (2 * root + 1 < n)
    {
        int child = 2 * root + 1;
        if (child + 1 < n && data[child + 1] > data[child])
            child++;
        if (data[root] >= data[child])
            return;
        Swap(root, child);
        root = child;
    }
}

void Array::HeapSort()
{
    for (int i = size / 2 - 1; i >= 0; i--)
        SiftDown(i, size);
    for (int end = size - 1; end > 0; end--)
    {
        Swap(0, end);
        SiftDown(0, end);
    }
}

// ---- 3.2.3 Сортировка Хоара: опорный элемент - средний, два указателя навстречу
void Array::Quick(int l, int r)
{
    int i = l, j = r, mid = data[(l + r) / 2];
    while (i <= j)
    {
        while (data[i] < mid)
            i++;
        while (data[j] > mid)
            j--;
        if (i <= j)
        {
            Swap(i, j);
            i++;
            j--;
        }
    }
    if (l < j)
        Quick(l, j);
    if (i < r)
        Quick(i, r);
}

void Array::HoareSort()
{
    if (size > 1)
        Quick(0, size - 1);
}

// ---- 3.2.4 Побитовая: делим массив по старшему биту (0 слева, 1 справа), затем по следующему...
// (знаковый бит инвертируем в Key, чтобы отрицательные числа шли раньше положительных)
void Array::Bit(int l, int r, int bit)
{
    if (l >= r || bit < 0)
        return;
    int i = l, j = r;
    while (i <= j)
    {
        while (i <= j && Key(data[i], bit) == 0)
            i++;
        while (i <= j && Key(data[j], bit) == 1)
            j--;
        if (i < j)
        {
            Swap(i, j);
            i++;
            j--;
        }
    }
    Bit(l, j, bit - 1);
    Bit(i, r, bit - 1);
}

void Array::BitSort() { Bit(0, size - 1, 31); }

// ---- 3.4 Тестирование на больших массивах
double Measure(Array &a, void (Array::*sort)())
{
    clock_t t = clock();
    (a.*sort)();
    return double(clock() - t) / CLOCKS_PER_SEC;
}

int main()
{
    // маленький пример
    Array s(8);
    s[0] = 5;
    s[1] = -2;
    s[2] = 9;
    s[3] = 1;
    s[4] = 7;
    s[5] = 0;
    s[6] = -8;
    s[7] = 3;
    Array t = s;
    t.ShellSort();
    cout << "Шелл: ";
    t.Output();
    t = s;
    t.HeapSort();
    cout << "Пирамида: ";
    t.Output();
    t = s;
    t.HoareSort();
    cout << "Хоар: ";
    t.Output();
    t = s;
    t.BitSort();
    cout << "Побитовая: ";
    t.Output();

    // 3.4: большие массивы
    const int N = 200000;
    Array base(N);
    base.FillRandom(1000000);
    cout << "\nМассив из " << N << " элементов, isSorted до сортировки: " << base.isSorted() << endl;

    Array a1 = base, a2 = base, a3 = base, a4 = base;
    double t1 = Measure(a1, &Array::ShellSort);
    double t2 = Measure(a2, &Array::HeapSort);
    double t3 = Measure(a3, &Array::HoareSort);
    double t4 = Measure(a4, &Array::BitSort);

    cout << "Шелл:      " << t1 << " c, isSorted = " << a1.isSorted() << endl;
    cout << "Пирамидальная: " << t2 << " c, isSorted = " << a2.isSorted() << endl;
    cout << "Хоар:      " << t3 << " c, isSorted = " << a3.isSorted() << endl;
    cout << "Побитовая: " << t4 << " c, isSorted = " << a4.isSorted() << endl;

    cout << "Результаты совпадают (operator ==): "
         << (a1 == a2 && a2 == a3 && a3 == a4) << endl;
    return 0;
}