#include <iostream>
#include <string>
using namespace std;

template <typename T>
class Box
{
private:
    T value;

public:
    // Конструктор
    Box(T v)
    {
        value = v;
    }

    // Метод set
    void set(T v)
    {
        value = v;
    }

    // Метод get
    T get() const
    {
        return value;
    }
};

int main()
{
    Box<int> intBox(10);
    Box<double> doubleBox(3.14);
    Box<string> stringBox("Hello, World!");

    cout << "intBox: " << intBox.get() << endl;
    cout << "doubleBox: " << doubleBox.get() << endl;
    cout << "stringBox: " << stringBox.get() << endl;

    return 0;
}