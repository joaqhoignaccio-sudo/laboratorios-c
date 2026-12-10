#include <iostream>
#include <cstring>
using namespace std;

class String
{
    char *line;
    int len;

public:
    String(int L = 80);          // конструктор с аргументом по умолчанию
    String(const char *s);       // конструктор со строкой
    String(const String &s);     // конструктор копирования
    ~String() { delete[] line; } // деструктор

    void Fill(const char *s);
    int Len() { return len; }
    void Print() { cout << line; }
    void Input();
    char &Index(int i);
    String &Plus(String &s2); // конкатенация (из лекции)

    char &operator[](int i) { return Index(i); }
    String &operator=(const String &s);
    String operator+(const String &s);
    String &operator+=(const String &s);
    bool operator==(const String &s) { return strcmp(line, s.line) == 0; }
    bool operator!=(const String &s) { return strcmp(line, s.line) != 0; }
    bool operator<(const String &s) { return strcmp(line, s.line) < 0; }
    bool operator>(const String &s) { return strcmp(line, s.line) > 0; }
};

String::String(int L)
{
    if (L < 1)
        L = 1;
    line = new char[L];
    len = 0;
    line[0] = '\0';
}

String::String(const char *s)
{
    len = strlen(s);
    line = new char[len + 1];
    strcpy(line, s);
}

String::String(const String &s)
{
    len = s.len;
    line = new char[len + 1];
    strcpy(line, s.line);
}

void String::Fill(const char *s)
{
    delete[] line;
    len = strlen(s);
    line = new char[len + 1];
    strcpy(line, s);
}

void String::Input()
{
    char buf[256];
    cin.getline(buf, 256);
    Fill(buf);
}

char &String::Index(int i)
{
    if (i < 0 || i >= len)
    {
        cout << "\nИндекс за пределами" << endl;
        exit(0);
    }
    return line[i];
}

String &String::Plus(String &s2)
{
    len += s2.len;
    char *t = new char[len + 1];
    strcpy(t, line);
    strcat(t, s2.line);
    delete[] line;
    line = t;
    return *this;
}

String &String::operator=(const String &s)
{
    if (this == &s)
        return *this; // защита от s = s
    delete[] line;
    len = s.len;
    line = new char[len + 1];
    strcpy(line, s.line);
    return *this;
}

String String::operator+(const String &s)
{
    String r(len + s.len + 1);
    strcpy(r.line, line);
    strcat(r.line, s.line);
    r.len = len + s.len;
    return r;
}

String &String::operator+=(const String &s)
{
    String tmp(s); // копия: безопасно для s += s
    return Plus(tmp);
}

int main()
{
    String s1("Hello"), s2(" world"), s3;
    cout << "Введите строку s3: ";
    s3.Input();

    cout << "s1 = ";
    s1.Print();
    cout << "  (len " << s1.Len() << ")" << endl;
    cout << "s3 = ";
    s3.Print();
    cout << "  (len " << s3.Len() << ")" << endl;

    String s4 = s1 + s2; // конструктор копирования + operator +
    cout << "s1 + s2 = ";
    s4.Print();
    cout << endl;

    String r = s1; // копия независима от s1
    r[0] = 'J';
    cout << "s1 = ";
    s1.Print();
    cout << ", r = ";
    r.Print();
    cout << endl;

    s1 += s2;
    cout << "s1 += s2 -> ";
    s1.Print();
    cout << endl;

    String a("abc"), b("abd");
    cout << "abc == abd: " << (a == b) << ", abc != abd: " << (a != b)
         << ", abc < abd: " << (a < b) << ", abc > abd: " << (a > b) << endl;

    String p("Объект "), q("класса String.");
    String *ps = new String(p.Plus(q)); // Plus + конструктор копирования
    ps->Print();
    cout << endl;
    delete ps;
    return 0;
}