#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int i = 1;
    cout << "Цикл с предусловием:" << endl;
    while (i <= 10) {
        cout << i << endl;
        i++;
    }
    return 0;
}
// Листинг 14.1 цикл с предусловием.
#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int i = 1;
    cout << "Цикл с постусловием:" << endl;
    do {
        cout << i << endl;
        i++;
    } while (i <= 10);
    return 0;
}
// Листинг 14.2 цикл с постусловием.
