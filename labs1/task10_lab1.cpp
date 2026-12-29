#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double Balance, Limit, Op;
    cout << "Введите начальный баланс: ";
    cin >> Balance;   
    cout << "Введите лимит (например, 1000): ";
    cin >> Limit;     

    while (true) {
        cout << "Введите операцию (0 — выход): ";
        cin >> Op;
        if (Op == 0) break;

        Balance += Op;
        cout << "Текущий баланс: " << Balance << endl;

        if (Balance < -Limit)
            cout << "Лимит превышен" << endl;
    }

    return 0;
}
