#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>

int readInt(const std::string& prompt, int min_val = std::numeric_limits<int>::min(), int max_val = std::numeric_limits<int>::max()) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) {
            if (val >= min_val && val <= max_val) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return val;
            }
            else {
                std::cout << "Ошибка: число вне диапазона [" << min_val << ", " << max_val << "]. Повторите ввод.\n";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
        else {
            std::cout << "Ошибка: некорректный ввод. Ожидалось целое число.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}
std::string readLine(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    std::getline(std::cin, line);
    return line;
}
// ЗАДАЧА 1. Подсчёт цифр и разрядов числа (Счастливые билеты)
bool isLucky(int number) {
    if (number < 0 || number > 999999) return false;
    int sum1 = 0, sum2 = 0;
    int temp = number;
    for (int i = 0; i < 3; ++i) {
        sum1 += temp % 10;
        temp /= 10;
    }
    for (int i = 0; i < 3; ++i) {
        sum2 += temp % 10;
        temp /= 10;
    }
    return sum1 == sum2;
}

int countLuckyInRange(int from, int to) {
    int count = 0;
    for (int i = from; i <= to; ++i) {
        if (isLucky(i)) count++;
    }
    return count;
}

void printFirstNLucky(int n) {
    int count = 0;
    for (int i = 0; i <= 999999 && count < n; ++i) {
        if (isLucky(i)) {
            std::cout << i << " ";
            count++;
            if (count % 10 == 0) std::cout << "\n";
        }
    }
    std::cout << "\n";
}

void task1() {
    int subChoice;
    do {
        std::cout << "\n--- Задача 1. Счастливые билеты ---\n";
        std::cout << "1. Проверить, является ли билет счастливым\n";
        std::cout << "2. Подсчитать количество счастливых билетов в диапазоне\n";
        std::cout << "3. Вывести первые N счастливых билетов\n";
        std::cout << "0. Вернуться в меню задачи\n";

        subChoice = readInt("Выберите действие: ", 0, 3);

        if (subChoice == 1) {
            int num = readInt("Введите номер билета (0-999999): ", 0, 999999);
            std::cout << (isLucky(num) ? "Билет СЧАСТЛИВЫЙ!\n" : "Билет НЕ СЧАСТЛИВЫЙ.\n");
        }
        else if (subChoice == 2) {
            int from = readInt("Введите начало диапазона (0-999999): ", 0, 999999);
            int to = readInt("Введите конец диапазона (0-999999): ", from, 999999);
            std::cout << "Количество счастливых билетов: " << countLuckyInRange(from, to) << "\n";
        }
        else if (subChoice == 3) {
            int n = readInt("Сколько билетов вывести? ", 1, 1000);
            std::cout << "Первые " << n << " счастливых билетов:\n";
            printFirstNLucky(n);
        }
    } while (subChoice != 0);
}
// ЗАДАЧА 2. ACSII ёлочка
void drawFirTree(int height, char needle, char trunk) {
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < height - 1 - i; ++j) std::cout << ' ';
        for (int j = 0; j < 2 * i + 1; ++j) std::cout << needle;
        std::cout << '\n';
    }
    int trunkWidth = height / 3;
    if (trunkWidth < 1) trunkWidth = 1;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < height - 1 - trunkWidth / 2; ++j) std::cout << ' ';
        for (int j = 0; j < trunkWidth; ++j) std::cout << trunk;
        std::cout << '\n';
    }
}

void drawDiamond(int size, char symbol) {
    for (int i = 0; i <= size; ++i) {
        for (int j = 0; j < size - i; ++j) std::cout << ' ';
        for (int j = 0; j < 2 * i + 1; ++j) std::cout << symbol;
        std::cout << '\n';
    }
    for (int i = size - 1; i >= 0; --i) {
        for (int j = 0; j < size - i; ++j) std::cout << ' ';
        for (int j = 0; j < 2 * i + 1; ++j) std::cout << symbol;
        std::cout << '\n';
    }
}

void task2() {
    int subChoice;
    do {
        std::cout << "\n--- Задача 2. Фигуры из символов ---\n";
        std::cout << "1. Нарисовать ёлку\n";
        std::cout << "2. Нарисовать ромб\n";
        std::cout << "0. Вернуться в меню задачи\n";

        subChoice = readInt("Выберите действие: ", 0, 2);

        if (subChoice == 1) {
            int h = readInt("Введите высоту ёлки (1-20): ", 1, 20);
            char needle = readLine("Введите символ хвои (1 символ): ")[0];
            char trunk = readLine("Введите символ ствола (1 символ): ")[0];
            drawFirTree(h, needle, trunk);
        }
        else if (subChoice == 2) {
            int s = readInt("Введите размер ромба (1-20): ", 1, 20);
            char sym = readLine("Введите символ (1 символ): ")[0];
            drawDiamond(s, sym);
        }
    } while (subChoice != 0);
}
// ЗАДАЧА 3. Массив: чётные и нечётные
void fillRandom(int arr[], int size) {
    for (int i = 0; i < size; ++i) arr[i] = rand() % 100 + 1;
}

void printArray(const int arr[], int size) {
    for (int i = 0; i < size; ++i) std::cout << arr[i] << " ";
    std::cout << "\n";
}

void splitEvenOdd(const int arr[], int size, int evenArr[], int& evenCount, int oddArr[], int& oddCount) {
    evenCount = 0; oddCount = 0;
    for (int i = 0; i < size; ++i) {
        if (arr[i] % 2 == 0) evenArr[evenCount++] = arr[i];
        else oddArr[oddCount++] = arr[i];
    }
}

int maxEven(const int arr[], int size) {
    int maxVal = -1;
    bool found = false;
    for (int i = 0; i < size; ++i) {
        if (arr[i] % 2 == 0) {
            if (!found || arr[i] > maxVal) {
                maxVal = arr[i];
                found = true;
            }
        }
    }
    return found ? maxVal : -1;
}

int minOdd(const int arr[], int size) {
    int minVal = -1;
    bool found = false;
    for (int i = 0; i < size; ++i) {
        if (arr[i] % 2 != 0) {
            if (!found || arr[i] < minVal) {
                minVal = arr[i];
                found = true;
            }
        }
    }
    return found ? minVal : -1;
}

void task3() {
    int size = readInt("Введите размер массива (1-1000): ", 1, 1000);
    int* arr = new int[size];
    fillRandom(arr, size);

    std::cout << "Исходный массив: ";
    printArray(arr, size);

    int* evenArr = new int[size];
    int* oddArr = new int[size];
    int evenCount = 0, oddCount = 0;

    splitEvenOdd(arr, size, evenArr, evenCount, oddArr, oddCount);

    std::cout << "Чётные элементы: ";
    printArray(evenArr, evenCount);
    std::cout << "Нечётные элементы: ";
    printArray(oddArr, oddCount);

    std::cout << "Максимальное чётное: " << maxEven(arr, size) << "\n";
    std::cout << "Минимальное нечётное: " << minOdd(arr, size) << "\n";

    delete[] arr;
    delete[] evenArr;
    delete[] oddArr;
}
// ЗАДАЧА 4. Сдвиг массива
void swapValues(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

void reverseArray(int arr[], int left, int right) {
    while (left < right) {
        swapValues(arr[left], arr[right]);
        left++;
        right--;
    }
}

void rotateLeft(int arr[], int size, int k) {
    if (size <= 1) return;
    k = k % size;
    if (k < 0) k += size;
    reverseArray(arr, 0, k - 1);
    reverseArray(arr, k, size - 1);
    reverseArray(arr, 0, size - 1);
}

void rotateRight(int arr[], int size, int k) {
    if (size <= 1) return;
    k = k % size;
    if (k < 0) k += size;
    rotateLeft(arr, size, size - k);
}

void task4() {
    int size = readInt("Введите размер массива (1-100): ", 1, 100);
    int* arr = new int[size];

    std::cout << "Заполните массив целыми числами:\n";
    for (int i = 0; i < size; ++i) {
        arr[i] = readInt("Элемент [" + std::to_string(i) + "]: ");
    }

    std::cout << "Исходный массив: ";
    printArray(arr, size);

    int k = readInt("На сколько позиций сдвинуть? (может быть отрицательным): ");

    int* arrLeft = new int[size];
    for (int i = 0; i < size; ++i) arrLeft[i] = arr[i];
    rotateLeft(arrLeft, size, k);
    std::cout << "Сдвиг влево на " << k << ": ";
    printArray(arrLeft, size);

    int* arrRight = new int[size];
    for (int i = 0; i < size; ++i) arrRight[i] = arr[i];
    rotateRight(arrRight, size, k);
    std::cout << "Сдвиг вправо на " << k << ": ";
    printArray(arrRight, size);

    delete[] arr;
    delete[] arrLeft;
    delete[] arrRight;
}
// ЗАДАЧА 5. Строка: подсчёт и замена (std::string)
int countChar(const std::string& s, char c) {
    int count = 0;
    for (char ch : s) if (ch == c) count++;
    return count;
}

int countWords(const std::string& s) {
    int count = 0;
    bool inWord = false;
    for (char c : s) {
        if (c != ' ') {
            if (!inWord) { count++; inWord = true; }
        }
        else {
            inWord = false;
        }
    }
    return count;
}
std::string removeChar(const std::string& s, char c) {
    std::string res = "";
    for (char ch : s) if (ch != c) res += ch;
    return res;
}

std::string replaceChar(const std::string& s, char from, char to) {
    std::string res = s;
    for (char& ch : res) if (ch == from) ch = to;
    return res;
}

std::string capitalizeWords(const std::string& s) {
    std::string res = s;
    bool newWord = true;
    for (char& c : res) {
        if (c != ' ') {
            if (newWord) {
                if (c >= 'a' && c <= 'z') c -= 32;
                newWord = false;
            }
        }
        else {
            newWord = true;
        }
    }
    return res;
}

std::string longestWord(const std::string& s) {
    std::string longest = "", current = "";
    for (char c : s) {
        if (c != ' ') {
            current += c;
        }
        else {
            if (current.length() > longest.length()) longest = current;
            current = "";
        }
    }
    if (current.length() > longest.length()) longest = current;
    return longest;
}

void task5() {
    std::string str = readLine("Введите строку: ");
    int subChoice;
    do {
        std::cout << "\n--- Задача 5. Операции со строкой ---\n";
        std::cout << "1. Подсчитать вхождения символа\n";
        std::cout << "2. Подсчитать количество слов\n";
        std::cout << "3. Удалить символ из строки\n";
        std::cout << "4. Заменить символ в строке\n";
        std::cout << "5. Сделать каждое слово с заглавной буквы\n";
        std::cout << "6. Найти самое длинное слово\n";
        std::cout << "0. Вернуться в меню задачи\n";

        subChoice = readInt("Выберите действие: ", 0, 6);

        if (subChoice == 1) {
            char c = readLine("Введите символ: ")[0];
            std::cout << "Вхождений: " << countChar(str, c) << "\n";
        }
        else if (subChoice == 2) {
            std::cout << "Количество слов: " << countWords(str) << "\n";
        }
        else if (subChoice == 3) {
            char c = readLine("Какой символ удалить? ")[0];
            std::cout << "Результат: " << removeChar(str, c) << "\n";
        }
        else if (subChoice == 4) {
            char from = readLine("Какой символ заменить? ")[0];
            char to = readLine("На какой символ заменить? ")[0];
            std::cout << "Результат: " << replaceChar(str, from, to) << "\n";
        }
        else if (subChoice == 5) {
            std::cout << "Результат: " << capitalizeWords(str) << "\n";
        }
        else if (subChoice == 6) {
            std::cout << "Самое длинное слово: " << longestWord(str) << "\n";
        }
    } while (subChoice != 0);
}
// ЗАДАЧА 6. Строки C-style: указатели и арифметика
int myStrlen(const char* str) {
    int len = 0;
    while (*str++) len++;
    return len;
}

bool myStreq(const char* a, const char* b) {
    while (*a && *b) {
        if (*a != *b) return false;
        a++; b++;
    }
    return *a == *b;
}

void myStrcpy(char* dest, const char* src) {
    while (*src) {
        *dest++ = *src++;
    }
    *dest = '\0';
}

void myStrcat(char* dest, const char* src) {
    while (*dest) dest++;
    while (*src) {
        *dest++ = *src++;
    }
    *dest = '\0';
}

int countVowelsCStr(const char* str) {
    const char* vowels = "aeiouAEIOUаеёиоуыэюяАЕЁИОУЫЭЮЯ";
    int count = 0;
    while (*str) {
        const char* v = vowels;
        while (*v) {
            if (*str == *v) { count++; break; }
            v++;
        }
        str++;
    }
    return count;
}

void toUpperCStr(char* str) {
    while (*str) {
        if (*str >= 'a' && *str <= 'z') *str -= 32;
        str++;
    }
}

void task6() {
    std::cout << "\n--- Задача 6. C-style строки ---\n";
    std::string s1 = readLine("Введите первую строку: ");
    std::string s2 = readLine("Введите вторую строку: ");

    int len1 = myStrlen(s1.c_str());
    int len2 = myStrlen(s2.c_str());

    std::cout << "Длина 1-й строки: " << len1 << "\n";
    std::cout << "Длина 2-й строки: " << len2 << "\n";
    std::cout << "Строки равны? " << (myStreq(s1.c_str(), s2.c_str()) ? "Да" : "Нет") << "\n";

    int totalLen = len1 + len2;
    char* concatStr = new char[totalLen + 1];
    myStrcpy(concatStr, s1.c_str());
    myStrcat(concatStr, s2.c_str());
    std::cout << "Склеенная строка: " << concatStr << "\n";

    std::cout << "Гласных в 1-й строке: " << countVowelsCStr(s1.c_str()) << "\n";

    char* upperStr = new char[len1 + 1];
    myStrcpy(upperStr, s1.c_str());
    toUpperCStr(upperStr);
    std::cout << "1-я строка в верхнем регистре: " << upperStr << "\n";

    delete[] concatStr;
    delete[] upperStr;
}
// ЗАДАЧА 7. Матрица: поиск и замена
void fillMatrixRandom(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            matrix[i][j] = rand() % 100;
}

void printMatrix(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            std::cout << matrix[i][j] << "\t";
        }
        std::cout << "\n";
    }
}

void findValue(int** matrix, int rows, int cols, int val, int& count, int& firstRow, int& firstCol) {
    count = 0; firstRow = -1; firstCol = -1;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] == val) {
                count++;
                if (firstRow == -1) { firstRow = i; firstCol = j; }
            }
        }
    }
}

void replaceValue(int** matrix, int rows, int cols, int oldVal, int newVal) {
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            if (matrix[i][j] == oldVal) matrix[i][j] = newVal;
}

void task7() {
    int rows = readInt("Введите количество строк (1-20): ", 1, 20);
    int cols = readInt("Введите количество столбцов (1-20): ", 1, 20);

    int** matrix = new int* [rows];
    for (int i = 0; i < rows; ++i) matrix[i] = new int[cols];

    fillMatrixRandom(matrix, rows, cols);
    std::cout << "Исходная матрица:\n";
    printMatrix(matrix, rows, cols);

    int val = readInt("Какое число найти? ");
    int count = 0, firstRow = -1, firstCol = -1;
    findValue(matrix, rows, cols, val, count, firstRow, firstCol);

    std::cout << "Найдено вхождений: " << count << "\n";
    if (firstRow != -1) {
        std::cout << "Координаты первого вхождения: [" << firstRow << "][" << firstCol << "]\n";
    }

    int newVal = readInt("На какое число заменить найденное? ");
    replaceValue(matrix, rows, cols, val, newVal);
    std::cout << "Матрица после замены:\n";
    printMatrix(matrix, rows, cols);

    for (int i = 0; i < rows; ++i) delete[] matrix[i];
    delete[] matrix;
}
// ЗАДАЧА 8. Матрица: диагонали
int sumMainDiagonal(int** matrix, int rows, int cols) {
    int sum = 0;
    int minDim = rows < cols ? rows : cols;
    for (int i = 0; i < minDim; ++i) sum += matrix[i][i];
    return sum;
}

int sumSecondaryDiagonal(int** matrix, int rows, int cols) {
    int sum = 0;
    int minDim = rows < cols ? rows : cols;
    for (int i = 0; i < minDim; ++i) sum += matrix[i][cols - 1 - i];
    return sum;
}

int sumAboveMain(int** matrix, int rows, int cols) {
    int sum = 0;
    for (int i = 0; i < rows; ++i)
        for (int j = i + 1; j < cols; ++j)
            sum += matrix[i][j];
    return sum;
}

int sumBelowMain(int** matrix, int rows, int cols) {
    int sum = 0;
    for (int i = 1; i < rows; ++i)
        for (int j = 0; j < i && j < cols; ++j)
            sum += matrix[i][j];
    return sum;
}

void printDiagonals(int** matrix, int rows, int cols) {
    int minDim = rows < cols ? rows : cols;

    std::cout << "Главная диагональ: ";
    for (int i = 0; i < minDim; ++i) std::cout << matrix[i][i] << " ";
    std::cout << "\n";

    std::cout << "Побочная диагональ: ";
    for (int i = 0; i < minDim; ++i) std::cout << matrix[i][cols - 1 - i] << " ";
    std::cout << "\n";
}
void task8() {
    int rows = readInt("Введите количество строк (1-20): ", 1, 20);
    int cols = readInt("Введите количество столбцов (1-20): ", 1, 20);

    int** matrix = new int* [rows];
    for (int i = 0; i < rows; ++i) matrix[i] = new int[cols];

    fillMatrixRandom(matrix, rows, cols);
    std::cout << "Исходная матрица:\n";
    printMatrix(matrix, rows, cols);

    std::cout << "Сумма главной диагонали: " << sumMainDiagonal(matrix, rows, cols) << "\n";
    std::cout << "Сумма побочной диагонали: " << sumSecondaryDiagonal(matrix, rows, cols) << "\n";
    std::cout << "Сумма выше главной диагонали: " << sumAboveMain(matrix, rows, cols) << "\n";
    std::cout << "Сумма ниже главной диагонали: " << sumBelowMain(matrix, rows, cols) << "\n";

    printDiagonals(matrix, rows, cols);

    for (int i = 0; i < rows; ++i) delete[] matrix[i];
    delete[] matrix;
}
// ГЛАВНОЕ МЕНЮ
int main() {
    setlocale(LC_ALL, "Rus");
    srand(static_cast<unsigned int>(time(0)));

    int choice;
    do {
        std::cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 3 ===\n";
        std::cout << "Задача 1. Подсчёт цифр и разрядов числа\n";
        std::cout << "Задача 2. Ёлочка из символов\n";
        std::cout << "Задача 3. Массив: чётные и нечётные\n";
        std::cout << "Задача 4. Сдвиг массива\n";
        std::cout << "Задача 5. Строка: подсчёт и замена\n";
        std::cout << "Задача 6. Строки C-style: указатели и арифметика\n";
        std::cout << "Задача 7. Матрица: поиск и замена\n";
        std::cout << "Задача 8. Матрица: диагонали\n";
        std::cout << "0. Выход\n\n";

        choice = readInt("Выберите задачу: ", 0, 8);

        if (choice == 0) break;

        bool repeat;
        do {
            switch (choice) {
            case 1: task1(); break;
            case 2: task2(); break;
            case 3: task3(); break;
            case 4: task4(); break;
            case 5: task5(); break;
            case 6: task6(); break;
            case 7: task7(); break;
            case 8: task8(); break;
            }

            std::cout << "\nЗадача завершена.\n";
            std::cout << "1. Выполнить задачу еще раз\n";
            std::cout << "2. Вернуться в главное меню\n";
            int subChoice = readInt("Выберите действие: ", 1, 2);
            repeat = (subChoice == 1);
        } while (repeat);

    } while (choice != 0);

    std::cout << "Программа завершена\n";
    return 0;
}
