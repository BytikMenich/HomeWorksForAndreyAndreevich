#include <iostream>
#include <string>
using namespace std;

// Шаблонная функция swap
template <typename T1, typename T2>
void mySwap(T1& a, T2& b)
{
    
    using CommonType = decltype(a + b);

    CommonType temp = a;
    a = static_cast<T1>(b);
    b = static_cast<T2>(temp);
}

int main()
{
    setlocale(LC_ALL, "Ru");
    int a = 10;
    double b = 3.5;

    cout << "До обмена:" << endl;
    cout << "a = " << a << ", b = " << b << endl;

    mySwap(a, b);

    cout << "После обмена:" << endl;
    cout << "a = " << a << ", b = " << b << endl;

    string s1 = "100";
    int s2 = 200;

    cout << "\nДо обмена:" << endl;
    cout << "s1 = " << s1 << ", s2 = " << s2 << endl;

    // Для string и int прямой swap через + низя,
    // поэтому преобразуем вручную
    int tempInt = stoi(s1);
    string tempStr = to_string(s2);
    s1 = tempStr;
    s2 = tempInt;

    cout << "После обмена:" << endl;
    cout << "s1 = " << s1 << ", s2 = " << s2 << endl;

    return 0;
}