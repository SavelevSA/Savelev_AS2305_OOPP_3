#pragma once
#include <iostream>

template <typename T>
T GetCorrectNumber(T min, T max)
{
    T x;
    while ((std::wcin >> x).fail()
           || std::wcin.peek() != '\n'
           || x < min || x > max)
    {
        std::wcin.clear();
        std::wcin.ignore(10000, '\n');
        std::wcout << L"Напишите число от " << min << L" до " << max << L": ";
    }
    return x;
}
