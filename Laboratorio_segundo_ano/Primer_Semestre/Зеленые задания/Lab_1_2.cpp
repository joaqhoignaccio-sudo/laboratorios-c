#include <iostream>
#include <cstdio>

class complex
{
    double re, im;

public:
    complex(double Re = 0, double Im = 0)
    {
        re = Re;
        im = Im;
    }

    double getRe() { return re; }
    void setRe(double r) { re = r; }
    double getIm() { return im; }
    void setIm(double i) { im = i; }

    bool operator==(const complex &c) { return re == c.re && im == c.im; }
    bool operator!=(const complex &c) { return !(re == c.re && im == c.im); }

    // модуль (корень считаем методом Ньютона, без cmath)
    double mod()
    {
        double x = re * re + im * im;
        if (x == 0)
            return 0;
        double y = x;
        for (int k = 0; k < 50; k++)
            y = (y + x / y) / 2;
        return y;
    }

    // преобразование в строку
    operator char *()
    {
        static char buf[64];
        std::sprintf(buf, "%.2f %c %.2fi", re, (im >= 0 ? '+' : '-'), (im >= 0 ? im : -im));
        return buf;
    }

    // комплексно-сопряженное число
    complex operator-() { return complex(re, -im); }

    complex operator+(const complex &c) { return complex(re + c.re, im + c.im); }
    complex operator+=(const complex &c)
    {
        re += c.re;
        im += c.im;
        return *this;
    }

    complex operator-(const complex &c) { return complex(re - c.re, im - c.im); }
    complex operator-=(const complex &c)
    {
        re -= c.re;
        im -= c.im;
        return *this;
    }

    complex operator*(const complex &c)
    {
        return complex(re * c.re - im * c.im, re * c.im + im * c.re);
    }
    complex operator*=(const complex &c)
    {
        double a = re * c.re - im * c.im;
        double b = re * c.im + im * c.re;
        re = a;
        im = b;
        return *this;
    }

    complex operator/(const complex &c)
    {
        double d = c.re * c.re + c.im * c.im;
        return complex((re * c.re + im * c.im) / d, (im * c.re - re * c.im) / d);
    }
    complex operator/=(const complex &c)
    {
        double d = c.re * c.re + c.im * c.im;
        double a = (re * c.re + im * c.im) / d;
        double b = (im * c.re - re * c.im) / d;
        re = a;
        im = b;
        return *this;
    }

    void complexInput()
    {
        std::cout << "  re: ";
        std::cin >> re;
        std::cout << "  im: ";
        std::cin >> im;
    }
    void complexOutput() { std::cout << (char *)(*this) << std::endl; }
};

int main()
{
    complex c1, c2;
    std::cout << "c1:" << std::endl;
    c1.complexInput();
    std::cout << "c2:" << std::endl;
    c2.complexInput();

    std::cout << "c1 = ";
    c1.complexOutput();
    std::cout << "c2 = ";
    c2.complexOutput();
    std::cout << "c1 == c2: " << (c1 == c2) << "   c1 != c2: " << (c1 != c2) << std::endl;
    std::cout << "mod(c1) = " << c1.mod() << std::endl;
    std::cout << "char* de c1 = " << (char *)c1 << std::endl;

    complex t = -c1;
    std::cout << "conjugado de c1 = ";
    t.complexOutput();
    t = c1 + c2;
    std::cout << "c1 + c2 = ";
    t.complexOutput();
    t = c1 - c2;
    std::cout << "c1 - c2 = ";
    t.complexOutput();
    t = c1 * c2;
    std::cout << "c1 * c2 = ";
    t.complexOutput();
    t = c1 / c2;
    std::cout << "c1 / c2 = ";
    t.complexOutput();

    t = c1;
    t += c2;
    std::cout << "c1 += c2 -> ";
    t.complexOutput();
    t = c1;
    t -= c2;
    std::cout << "c1 -= c2 -> ";
    t.complexOutput();
    t = c1;
    t *= c2;
    std::cout << "c1 *= c2 -> ";
    t.complexOutput();
    t = c1;
    t /= c2;
    std::cout << "c1 /= c2 -> ";
    t.complexOutput();

    complex z;    // по умолчанию 0 + 0i
    complex w(5); // 5 + 0i
    std::cout << "z = " << (char *)z << ",  w = " << (char *)w << std::endl;
    return 0;
}