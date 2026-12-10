#include <iostream>
#include <cstring>
using namespace std;

// ---------------- Булев вектор (биты упакованы в байты) ----------------
class BoolVector
{
    unsigned char *bits; // bits[i / 8], бит номер i % 8
    int n;               // количество булевых компонент
    int bytes;           // количество байтов

public:
    BoolVector(int nn = 1, bool val = false);
    BoolVector(const char *s); // из строки "10110"
    BoolVector(const BoolVector &v);
    ~BoolVector() { delete[] bits; }

    int Length() const { return n; }
    void Set1(int i) { bits[i / 8] |= (1 << (i % 8)); }
    void Set0(int i) { bits[i / 8] &= ~(1 << (i % 8)); }
    bool Get(int i) const { return (bits[i / 8] >> (i % 8)) & 1; }
    bool operator[](int i) const { return Get(i); }

    BoolVector &operator=(const BoolVector &v);
    bool operator==(const BoolVector &v) const;
    BoolVector operator|(const BoolVector &v) const;
    BoolVector operator&(const BoolVector &v) const;
    BoolVector operator^(const BoolVector &v) const;
    BoolVector operator~() const;
    BoolVector operator<<(int k) const; // сдвиг влево (в записи "10110")
    BoolVector operator>>(int k) const; // сдвиг вправо

    int Weight() const; // вес = число единиц
    void Print() const;
};

BoolVector::BoolVector(int nn, bool val)
{
    n = nn;
    bytes = (n + 7) / 8;
    bits = new unsigned char[bytes > 0 ? bytes : 1];
    for (int i = 0; i < bytes; i++)
        bits[i] = 0;
    if (val)
        for (int i = 0; i < n; i++)
            Set1(i);
}

BoolVector::BoolVector(const char *s)
{
    n = strlen(s);
    bytes = (n + 7) / 8;
    bits = new unsigned char[bytes > 0 ? bytes : 1];
    for (int i = 0; i < bytes; i++)
        bits[i] = 0;
    for (int i = 0; i < n; i++)
        if (s[i] == '1')
            Set1(i);
}

BoolVector::BoolVector(const BoolVector &v)
{
    n = v.n;
    bytes = v.bytes;
    bits = new unsigned char[bytes > 0 ? bytes : 1];
    for (int i = 0; i < bytes; i++)
        bits[i] = v.bits[i];
}

BoolVector &BoolVector::operator=(const BoolVector &v)
{
    if (this == &v)
        return *this;
    delete[] bits;
    n = v.n;
    bytes = v.bytes;
    bits = new unsigned char[bytes > 0 ? bytes : 1];
    for (int i = 0; i < bytes; i++)
        bits[i] = v.bits[i];
    return *this;
}

bool BoolVector::operator==(const BoolVector &v) const
{
    if (n != v.n)
        return false;
    for (int i = 0; i < n; i++)
        if (Get(i) != v.Get(i))
            return false;
    return true;
}

BoolVector BoolVector::operator|(const BoolVector &v) const
{
    BoolVector r(n);
    for (int i = 0; i < bytes; i++)
        r.bits[i] = bits[i] | v.bits[i];
    return r;
}

BoolVector BoolVector::operator&(const BoolVector &v) const
{
    BoolVector r(n);
    for (int i = 0; i < bytes; i++)
        r.bits[i] = bits[i] & v.bits[i];
    return r;
}

BoolVector BoolVector::operator^(const BoolVector &v) const
{
    BoolVector r(n);
    for (int i = 0; i < bytes; i++)
        r.bits[i] = bits[i] ^ v.bits[i];
    return r;
}

BoolVector BoolVector::operator~() const
{
    BoolVector r(n);
    for (int i = 0; i < n; i++)
        if (!Get(i))
            r.Set1(i); // инвертируем только n бит
    return r;
}

BoolVector BoolVector::operator<<(int k) const
{
    BoolVector r(n);
    for (int i = 0; i + k < n; i++)
        if (Get(i + k))
            r.Set1(i);
    return r;
}

BoolVector BoolVector::operator>>(int k) const
{
    BoolVector r(n);
    for (int i = k; i < n; i++)
        if (Get(i - k))
            r.Set1(i);
    return r;
}

int BoolVector::Weight() const
{
    int w = 0;
    for (int i = 0; i < n; i++)
        if (Get(i))
            w++;
    return w;
}

void BoolVector::Print() const
{
    for (int i = 0; i < n; i++)
        cout << Get(i);
}

// ---------------- Булева матрица (массив булевых векторов) ----------------
class BoolMatrix
{
    BoolVector *rows;
    int m, n; // m строк, n столбцов

public:
    BoolMatrix(int mm = 1, int nn = 1);
    BoolMatrix(const BoolMatrix &a);
    ~BoolMatrix() { delete[] rows; }

    BoolVector &operator[](int i) { return rows[i]; }
    BoolMatrix &operator=(const BoolMatrix &a);
    BoolMatrix operator|(const BoolMatrix &a);
    BoolMatrix operator&(const BoolMatrix &a);
    BoolMatrix operator*(const BoolMatrix &a); // булево произведение
    void Print();
};

BoolMatrix::BoolMatrix(int mm, int nn)
{
    m = mm;
    n = nn;
    rows = new BoolVector[m];
    for (int i = 0; i < m; i++)
        rows[i] = BoolVector(n);
}

BoolMatrix::BoolMatrix(const BoolMatrix &a)
{
    m = a.m;
    n = a.n;
    rows = new BoolVector[m];
    for (int i = 0; i < m; i++)
        rows[i] = a.rows[i];
}

BoolMatrix &BoolMatrix::operator=(const BoolMatrix &a)
{
    if (this == &a)
        return *this;
    delete[] rows;
    m = a.m;
    n = a.n;
    rows = new BoolVector[m];
    for (int i = 0; i < m; i++)
        rows[i] = a.rows[i];
    return *this;
}

BoolMatrix BoolMatrix::operator|(const BoolMatrix &a)
{
    BoolMatrix r(m, n);
    for (int i = 0; i < m; i++)
        r.rows[i] = rows[i] | a.rows[i];
    return r;
}

BoolMatrix BoolMatrix::operator&(const BoolMatrix &a)
{
    BoolMatrix r(m, n);
    for (int i = 0; i < m; i++)
        r.rows[i] = rows[i] & a.rows[i];
    return r;
}

BoolMatrix BoolMatrix::operator*(const BoolMatrix &a)
{
    BoolMatrix r(m, a.n);
    for (int i = 0; i < m; i++)
        for (int k = 0; k < n; k++)
            if (rows[i][k])
                r.rows[i] = r.rows[i] | a.rows[k];
    return r;
}

void BoolMatrix::Print()
{
    for (int i = 0; i < m; i++)
    {
        rows[i].Print();
        cout << endl;
    }
}

int main()
{
    BoolVector a("10110"), b("11000");
    cout << "a = ";
    a.Print();
    cout << "   b = ";
    b.Print();
    cout << endl;
    cout << "a | b = ";
    (a | b).Print();
    cout << endl;
    cout << "a & b = ";
    (a & b).Print();
    cout << endl;
    cout << "a ^ b = ";
    (a ^ b).Print();
    cout << endl;
    cout << "~a    = ";
    (~a).Print();
    cout << endl;
    cout << "a << 1 = ";
    (a << 1).Print();
    cout << endl;
    cout << "a >> 1 = ";
    (a >> 1).Print();
    cout << endl;
    cout << "вес a = " << a.Weight() << endl;
    BoolVector c = a;
    c.Set0(0);
    c.Set1(1);
    cout << "c = ";
    c.Print();
    cout << ",  c == a: " << (c == a) << endl;

    BoolMatrix A(3, 3);
    A[0].Set1(1);
    A[1].Set1(2); // ребра 0->1, 1->2
    cout << "A:" << endl;
    A.Print();
    BoolMatrix A2 = A * A; // пути длины 2
    cout << "A * A:" << endl;
    A2.Print();
    cout << "A | A*A:" << endl;
    (A | A2).Print();
    return 0;
}