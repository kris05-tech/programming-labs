#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    const double RATE = 90.5; 
    double rubles;
    cout << "Введите сумму в рублях: ";
    cin >> rubles;
    double dollars = rubles / RATE;
    cout << fixed << setprecision(2);
    cout << rubles << " рублей = " << dollars << " долларов" << endl;
    return 0;
}
