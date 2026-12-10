#include <iostream>
using namespace std;

struct Complex
{
    double re, im;

    void complexInput();
    void complexOutput();
    bool isEqual(Complex c2);
    double mod();
    Complex sum(Complex c2);
    Complex sub(Complex c2);
    Complex mult(Complex c2);
    Complex div(Complex c2);
};

void Complex::complexInput()
{
    cout << "re: ";
    cin >> re;
    cout << "im: ";
    cin >> im;
}

void Complex::complexOutput()
{
    if (im >= 0)
    {
        cout << re << " + " << im << "i" << endl;
    }
    else
    {
        cout << re << " - " << -im << "i" << endl;
    }
}

bool Complex::isEqual(Complex c2)
{
    if (re == c2.re && im == c2.im)
    {
        return true;
    }
    return false;
}

double Complex::mod()
{
    double x = re * re + im * im;
    if (x == 0)
        return 0;
    double y = x;
    for (int i = 0; i < 50; i++)
    {
        y = (y + x / y) / 2;
    }
    return y;
}

Complex Complex::sum(Complex c2)
{
    Complex res;
    res.re = re + c2.re;
    res.im = im + c2.im;
    return res;
}

Complex Complex::sub(Complex c2)
{
    Complex res;
    res.re = re - c2.re;
    res.im = im - c2.im;
    return res;
}

Complex Complex::mult(Complex c2)
{
    Complex res;
    res.re = re * c2.re - im * c2.im;
    res.im = re * c2.im + im * c2.re;
    return res;
}

Complex Complex::div(Complex c2)
{
    Complex res;
    double d = c2.re * c2.re + c2.im * c2.im;
    res.re = (re * c2.re + im * c2.im) / d;
    res.im = (im * c2.re - re * c2.im) / d;
    return res;
}

int main()
{
    Complex c1, c2;

    cout << "Number 1:" << endl;
    c1.complexInput();
    cout << "Number 2:" << endl;
    c2.complexInput();

    cout << "c1 = ";
    c1.complexOutput();
    cout << "c2 = ";
    c2.complexOutput();

    cout << "Equal? " << c1.isEqual(c2) << endl;
    cout << "Modulo of c1 = " << c1.mod() << endl;

    Complex s = c1.sum(c2);
    cout << "Sum = ";
    s.complexOutput();

    Complex r = c1.sub(c2);
    cout << "Sub = ";
    r.complexOutput();

    Complex mu = c1.mult(c2);
    cout << "Mult = ";
    mu.complexOutput();

    Complex di = c1.div(c2);
    cout << "Div = ";
    di.complexOutput();

    return 0;
}