#include <iostream>
#include <string>
using namespace std;

int main() {
    int a = 10;
    int b = 50;

    int& ref = a;
    int* ptr = &a;

    ref = 20;
    *ptr = 30;

    ptr = &b;
    *ptr = 100;

    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "ref = " << ref << endl;
    cout << "*ptr = " << *ptr << endl;
}
