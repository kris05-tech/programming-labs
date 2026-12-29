#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int S;
    cout << "Введите сумму денег: ";
    cin >> S;   

    if (S >= 50)
        cout << "Можно купить пирожок" << endl;
    else
        cout << "Денег недостаточно" << endl;

    return 0;
}
