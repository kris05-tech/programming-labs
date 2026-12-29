#include <iostream>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <new>
#include <iomanip>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

#ifdef _WIN32
bool convertToUtf8(char* text, int size) {
    DWORD mode;
    if (!GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &mode)) {
        return true; 
    }

    UINT cp = GetConsoleCP();
    if (cp == CP_UTF8) {
        return true;
    }

    wchar_t wide[2048];
    char result[4096];
    int wideLen = MultiByteToWideChar(cp, 0, text, -1, wide, 2048);
    if (wideLen <= 0) {
        return true;
    }
    int utfLen = WideCharToMultiByte(CP_UTF8, 0, wide, -1, result, sizeof(result), nullptr, nullptr);
    if (utfLen <= 0) {
        return true;
    }
    if (utfLen > size) {
        return false;
    }
    for (int i = 0; i < utfLen; i++) {
        text[i] = result[i];
    }
    return true;
}
#endif
bool readLine(char* buffer, int size, const char* prompt) {
    while (true) {
        cout << prompt;
        cin.getline(buffer, size);

        if (cin.eof()) {
            return false;
        }
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Строка слишком длинная, введите короче.\n";
            continue;
        }
#ifdef _WIN32
        if (!convertToUtf8(buffer, size)) {
            cout << "Строка слишком длинная, введите короче.\n";
            continue;
        }
#endif
        return true;
    }
}
int readInt(const char* prompt) {
    char buffer[128];
    while (true) {
        cout << prompt;
        cin.getline(buffer, 128);

        if (cin.eof()) {
            exit(0);
        }
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Слишком длинный ввод.\n";
            continue;
        }

        char* end = nullptr;
        long value = strtol(buffer, &end, 10);
        if (end == buffer) {
            cout << "Ошибка: введите целое число.\n";
            continue;
        }
        while (*end == ' ' || *end == '\t') {
            end++;
        }
        if (*end != '\0') {
            cout << "Ошибка: введите целое число.\n";
            continue;
        }
        if (value < INT_MIN || value > INT_MAX) {
            cout << "Ошибка: число вне диапазона.\n";
            continue;
        }
        return (int)value;
    }
}
double readDouble(const char* prompt) {
    char buffer[128];
    while (true) {
        cout << prompt;
        cin.getline(buffer, 128);

        if (cin.eof()) {
            exit(0);
        }
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Слишком длинный ввод.\n";
            continue;
        }

        char* end = nullptr;
        double value = strtod(buffer, &end);
        if (end == buffer) {
            cout << "Ошибка: введите число.\n";
            continue;
        }
        while (*end == ' ' || *end == '\t') {
            end++;
        }
        if (*end != '\0') {
            cout << "Ошибка: введите число.\n";
            continue;
        }
        return value;
    }
}
int readIntInRange(const char* prompt, int minValue, int maxValue) {
    while (true) {
        int value = readInt(prompt);
        if (value >= minValue && value <= maxValue) {
            return value;
        }
        cout << "Ошибка: число должно быть от " << minValue
             << " до " << maxValue << ".\n";
    }
}
// Задача 1. Анализатор успеваемости 
const int GROUP_SIZE = 15;

void task1() {
    cout << "\n--- Задача 1. Анализатор успеваемости группы ---\n";

    int grades[GROUP_SIZE];
    int counts[6] = {0}; 
    int sum = 0;

    for (int i = 0; i < GROUP_SIZE; i++) {
        grades[i] = 2 + rand() % 4; 
        counts[grades[i]]++;
        sum += grades[i];
    }

    cout << "Оценки студентов: ";
    for (int i = 0; i < GROUP_SIZE; i++) {
        cout << grades[i] << " ";
    }
    cout << "\n";

    double average = (double)sum / GROUP_SIZE;
    int failing = counts[2];
    double excellentPercent = counts[5] * 100.0 / GROUP_SIZE;
    int maxCount = 0;
    for (int g = 2; g <= 5; g++) {
        if (counts[g] > maxCount) {
            maxCount = counts[g];
        }
    }
    cout << fixed << setprecision(2);
    cout << "Средний балл группы: " << average << "\n";
    cout << "Неуспевающих студентов: " << failing << "\n";
    cout << "Отличников: " << excellentPercent << "%\n";
    cout << "Самая частая оценка (мода): ";
    for (int g = 2; g <= 5; g++) {
        if (counts[g] == maxCount) {
            cout << g << " ";
        }
    }
    cout << "(встречается " << maxCount << " раз)\n";
    cout << "Пятерок: " << counts[5] << "\n";
    cout << "Четверок: " << counts[4] << "\n";
    cout << "Троек: " << counts[3] << "\n";
    cout << "Двоек: " << counts[2] << "\n";
}
// Задача 2. Калькулятор с историей 
const int HISTORY_SIZE = 5;
struct CalcRecord {
    double a;
    double b;
    char op;
    double result;
    bool ok; 
};
void calculate(double* a, double* b, char op, double* result, bool* ok) {
    *ok = true;
    switch (op) {
        case '+':
            *result = *a + *b;
            break;
        case '-':
            *result = *a - *b;
            break;
        case '*':
            *result = *a * *b;
            break;
        case '/':
            if (*b == 0) {
                *ok = false;
            } else {
                *result = *a / *b;
            }
            break;
        default:
            *ok = false;
            break;
    }
}
void swapValues(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}
void findMinMax(const int* arr, int n, int* minValue, int* maxValue) {
    *minValue = *arr;
    *maxValue = *arr;
    for (int i = 1; i < n; i++) {
        const int* current = arr + i;
        if (*current < *minValue) {
            *minValue = *current;
        }
        if (*current > *maxValue) {
            *maxValue = *current;
        }
    }
}
void printHistory(const CalcRecord* history, int count, int next) {
    if (count == 0) {
        cout << "История пуста.\n";
        return;
    }

    int start;
    if (count < HISTORY_SIZE) {
        start = 0;
    } else {
        start = next; 
    }

    cout << "Последние операции:\n";
    for (int i = 0; i < count; i++) {
        int index = (start + i) % HISTORY_SIZE;
        const CalcRecord* rec = history + index;
        cout << i + 1 << ") " << rec->a << " " << rec->op << " " << rec->b;
        if (rec->ok) {
            cout << " = " << rec->result << "\n";
        } else {
            cout << " - ошибка (деление на ноль)\n";
        }
    }
}
void task2() {
    cout << "\n--- Задача 2. Умный калькулятор с историей операций ---\n";

    CalcRecord history[HISTORY_SIZE];
    int historyCount = 0;
    int nextRecord = 0;

    while (true) {
        cout << "\n1. Выполнить операцию\n";
        cout << "2. Показать историю\n";
        cout << "3. Поменять местами два числа\n";
        cout << "4. Найти минимум и максимум\n";
        cout << "0. Завершить задачу\n";
        int choice = readIntInRange("Выберите действие: ", 0, 4);

        if (choice == 0) {
            break;
        }

        if (choice == 1) {
            double a = readDouble("Введите первое число: ");
            double b = readDouble("Введите второе число: ");

            char opBuffer[16];
            char op = 0;
            while (op != '+' && op != '-' && op != '*' && op != '/') {
                if (!readLine(opBuffer, 16, "Введите операцию (+, -, *, /): ")) {
                    exit(0);
                }
                char* p = opBuffer;
                while (*p == ' ') {
                    p++;
                }
                op = *p;
            }
            CalcRecord rec;
            rec.a = a;
            rec.b = b;
            rec.op = op;
            rec.result = 0;
            rec.ok = true;
            calculate(&a, &b, op, &rec.result, &rec.ok);

            if (rec.ok) {
                cout << "Результат: " << rec.a << " " << rec.op << " "
                     << rec.b << " = " << rec.result << "\n";
            } else {
                cout << "Ошибка: деление на ноль.\n";
            }
            *(history + nextRecord) = rec;
            nextRecord = (nextRecord + 1) % HISTORY_SIZE;
            if (historyCount < HISTORY_SIZE) {
                historyCount++;
            }
        } else if (choice == 2) {
            printHistory(history, historyCount, nextRecord);
        } else if (choice == 3) {
            int x = readInt("Введите первое целое число: ");
            int y = readInt("Введите второе целое число: ");
            cout << "До обмена: " << x << " и " << y << "\n";
            swapValues(&x, &y);
            cout << "После обмена: " << x << " и " << y << "\n";
        } else if (choice == 4) {
            int n = readIntInRange("Сколько чисел ввести (1-50): ", 1, 50);
            int numbers[50];
            for (int i = 0; i < n; i++) {
                numbers[i] = readInt("Число: ");
            }
            int minValue, maxValue;
            findMinMax(numbers, n, &minValue, &maxValue);
            cout << "Минимум: " << minValue << "\n";
            cout << "Максимум: " << maxValue << "\n";
        }
    }
}
// Задача 3. Палиндромы и анаграммы 
const int MAX_LINE = 256;
int myStrLen(const char* s) {
    int len = 0;
    while (*(s + len) != '\0') {
        len++;
    }
    return len;
}
bool isLetter(unsigned char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c >= 0x80;
}
void toLowerString(char* s) {
    for (int i = 0; s[i] != '\0'; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c >= 'A' && c <= 'Z') {
            s[i] = c + 32;
        } else if (c == 0xD0 || c == 0xD1) {
            unsigned char next = (unsigned char)s[i + 1];
            if (c == 0xD0 && next >= 0x90 && next <= 0xAF) {
                s[i + 1] = next + 0x20;
            } else if (c == 0xD0 && next == 0x81) {
                s[i] = (char)0xD1;
                s[i + 1] = (char)0x91;
            }
            i++; 
        }
    }
}
void cleanString(const char* src, char* dst) {
    int j = 0;
    for (int i = 0; src[i] != '\0'; i++) {
        if (isLetter((unsigned char)src[i])) {
            dst[j++] = src[i];
        }
    }
    dst[j] = '\0';
}
bool isPalindrome(const char* s) {
    char copy[MAX_LINE];
    char* dst = copy;
    for (const char* p = s; *p != '\0' && (p - s) < MAX_LINE - 1; p++) {
        if (isLetter((unsigned char)*p)) {
            *dst = *p;
            dst++;
        }
    }
    *dst = '\0';
    toLowerString(copy);
    int len = myStrLen(copy);
    if (len == 0) {
        return true;
    }
    int starts[MAX_LINE];
    int count = 0;
    for (int i = 0; i < len; i++) {
        starts[count] = i;
        count++;
        if ((unsigned char)copy[i] >= 0xC0) {
            i++; 
        }
    }

    int left = 0;
    int right = count - 1;
    while (left < right) {
        int startLeft = starts[left];
        int startRight = starts[right];
        int lenLeft = ((unsigned char)copy[startLeft] >= 0xC0) ? 2 : 1;
        int lenRight = ((unsigned char)copy[startRight] >= 0xC0) ? 2 : 1;

        if (lenLeft != lenRight) {
            return false;
        }
        for (int k = 0; k < lenLeft; k++) {
            if (copy[startLeft + k] != copy[startRight + k]) {
                return false;
            }
        }
        left++;
        right--;
    }
    return true;
}
bool areAnagrams(const char* a, const char* b) {
    char first[MAX_LINE];
    char second[MAX_LINE];

    cleanString(a, first);
    cleanString(b, second);
    toLowerString(first);
    toLowerString(second);

    int len1 = myStrLen(first);
    int len2 = myStrLen(second);
    if (len1 != len2) {
        return false;
    }
    for (int i = 0; i < len1 - 1; i++) {
        for (int j = 0; j < len1 - 1 - i; j++) {
            if (first[j] > first[j + 1]) {
                char temp = first[j];
                first[j] = first[j + 1];
                first[j + 1] = temp;
            }
            if (second[j] > second[j + 1]) {
                char temp = second[j];
                second[j] = second[j + 1];
                second[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < len1; i++) {
        if (first[i] != second[i]) {
            return false;
        }
    }
    return true;
}
void reverseString(char* s) {
    int len = myStrLen(s);
    char temp[MAX_LINE];
    int pos = 0;

    int i = len - 1;
    while (i >= 0) {
        unsigned char c = (unsigned char)s[i];
        if (c >= 0x80 && c <= 0xBF && i > 0) {
            temp[pos++] = s[i - 1];
            temp[pos++] = s[i];
            i -= 2;
        } else {
            temp[pos++] = s[i];
            i--;
        }
    }
    temp[pos] = '\0';

    char* dst = s;
    for (int j = 0; j <= pos; j++) {
        *(dst + j) = temp[j];
    }
}
int countWords(const char* s) {
    int count = 0;
    bool inWord = false;
    for (const char* p = s; *p != '\0'; p++) {
        if (isLetter((unsigned char)*p)) {
            if (!inWord) {
                count++;
                inWord = true;
            }
        } else {
            inWord = false;
        }
    }
    return count;
}
void findLongestWord(const char* s, char* result) {
    int bestLen = 0;
    const char* bestStart = s;

    const char* p = s;
    while (*p != '\0') {
        while (*p != '\0' && !isLetter((unsigned char)*p)) {
            p++;
        }
        const char* wordStart = p;
        while (*p != '\0' && isLetter((unsigned char)*p)) {
            p++;
        }
        int len = (int)(p - wordStart);
        if (len > bestLen) {
            bestLen = len;
            bestStart = wordStart;
        }
    }

    for (int i = 0; i < bestLen; i++) {
        result[i] = bestStart[i];
    }
    result[bestLen] = '\0';
}

void task3() {
    cout << "\n--- Задача 3. Детектор палиндромов и анаграмм ---\n";

    char line[MAX_LINE];
    char secondLine[MAX_LINE];
    if (!readLine(line, MAX_LINE, "Введите строку: ")) {
        return;
    }

    if (myStrLen(line) == 0) {
        cout << "Пустая строка.\n";
        return;
    }

    cout << "Строка: " << line << "\n";
    cout << "Длина строки: " << myStrLen(line) << "\n";
    cout << "Количество слов: " << countWords(line) << "\n";

    char longest[MAX_LINE];
    findLongestWord(line, longest);
    cout << "Самое длинное слово: " << longest << "\n";

    char cleaned[MAX_LINE];
    cleanString(line, cleaned);
    cout << "После очистки от небуквенных символов: " << cleaned << "\n";

    if (isPalindrome(line)) {
        cout << "Строка является палиндромом.\n";
    } else {
        cout << "Строка не является палиндромом.\n";
    }
    char reversed[MAX_LINE];
    for (int i = 0; i < MAX_LINE; i++) {
        reversed[i] = line[i];
        if (line[i] == '\0') {
            break;
        }
    }
    reverseString(reversed);
    cout << "Перевернутая строка: " << reversed << "\n";

    if (!readLine(secondLine, MAX_LINE, "Введите вторую строку для проверки на анаграмму: ")) {
        return;
    }

    if (areAnagrams(line, secondLine)) {
        cout << "Строки являются анаграммами.\n";
    } else {
        cout << "Строки не являются анаграммами.\n";
    }
}
// Задача 4. Транспонирование матрицы 
int** createMatrix(int rows, int cols) {
    int** matrix = new (nothrow) int*[rows];
    if (matrix == nullptr) {
        return nullptr;
    }

    for (int i = 0; i < rows; i++) {
        matrix[i] = new (nothrow) int[cols];
        if (matrix[i] == nullptr) {
            for (int j = 0; j < i; j++) {
                delete[] matrix[j];
            }
            delete[] matrix;
            return nullptr;
        }
    }
    return matrix;
}

void freeMatrix(int** matrix, int rows) {
    if (matrix == nullptr) {
        return;
    }
    for (int i = 0; i < rows; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

void printMatrix(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << setw(5) << matrix[i][j];
        }
        cout << "\n";
    }
}
int** transposeMatrix(int** src, int rows, int cols) {
    int** result = createMatrix(cols, rows);
    if (result == nullptr) {
        return nullptr;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[j][i] = src[i][j];
        }
    }
    return result;
}
void task4() {
    cout << "\n--- Задача 4. Транспонирование матрицы ---\n";

    int rows = readIntInRange("Введите количество строк M (1-50): ", 1, 50);
    int cols = readIntInRange("Введите количество столбцов N (1-50): ", 1, 50);

    int** matrix = createMatrix(rows, cols);
    if (matrix == nullptr) {
        cout << "Ошибка: не удалось выделить память.\n";
        return;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 100;
        }
    }

    cout << "\nИсходная матрица " << rows << "x" << cols << ":\n";
    printMatrix(matrix, rows, cols);
    cout << "Сумма элементов по строкам: ";
    for (int i = 0; i < rows; i++) {
        int sum = 0;
        for (int j = 0; j < cols; j++) {
            sum += matrix[i][j];
        }
        cout << sum << " ";
    }
    cout << "\n";
    cout << "Сумма элементов по столбцам: ";
    for (int j = 0; j < cols; j++) {
        int sum = 0;
        for (int i = 0; i < rows; i++) {
            sum += matrix[i][j];
        }
        cout << sum << " ";
    }
    cout << "\n";

    int** transposed = transposeMatrix(matrix, rows, cols);
    if (transposed == nullptr) {
        cout << "Ошибка: не удалось выделить память для транспонированной матрицы.\n";
        freeMatrix(matrix, rows);
        return;
    }

    cout << "\nТранспонированная матрица " << cols << "x" << rows << ":\n";
    printMatrix(transposed, cols, rows);

    freeMatrix(matrix, rows);
    freeMatrix(transposed, cols);
}
// Задача 5. Библиотека книг
const int MAX_BOOK_LINE = 150;
struct Book {
    char* title;
    char* author;
    int year;
};
char* copyString(const char* src) {
    int len = myStrLen(src);
    char* dst = new (nothrow) char[len + 1];
    if (dst == nullptr) {
        return nullptr;
    }
    for (int i = 0; i <= len; i++) {
        dst[i] = src[i];
    }
    return dst;
}
bool containsText(const char* text, const char* part) {
    char textCopy[MAX_BOOK_LINE];
    char partCopy[MAX_BOOK_LINE];

    int i = 0;
    while (text[i] != '\0' && i < MAX_BOOK_LINE - 1) {
        textCopy[i] = text[i];
        i++;
    }
    textCopy[i] = '\0';

    i = 0;
    while (part[i] != '\0' && i < MAX_BOOK_LINE - 1) {
        partCopy[i] = part[i];
        i++;
    }
    partCopy[i] = '\0';

    toLowerString(textCopy);
    toLowerString(partCopy);

    int textLen = myStrLen(textCopy);
    int partLen = myStrLen(partCopy);
    if (partLen == 0) {
        return true;
    }

    for (int start = 0; start + partLen <= textLen; start++) {
        bool found = true;
        for (int k = 0; k < partLen; k++) {
            if (textCopy[start + k] != partCopy[k]) {
                found = false;
                break;
            }
        }
        if (found) {
            return true;
        }
    }
    return false;
}
bool growLibrary(Book*& books, int count, int& capacity) {
    int newCapacity = capacity * 2;
    Book* newBooks = new (nothrow) Book[newCapacity];
    if (newBooks == nullptr) {
        return false;
    }
    for (int i = 0; i < count; i++) {
        newBooks[i] = books[i];
    }
    delete[] books;
    books = newBooks;
    capacity = newCapacity;
    return true;
}

bool addBook(Book*& books, int& count, int& capacity) {
    char title[MAX_BOOK_LINE];
    char author[MAX_BOOK_LINE];

    if (!readLine(title, MAX_BOOK_LINE, "Название книги: ")) {
        return false;
    }
    if (myStrLen(title) == 0) {
        cout << "Название не может быть пустым.\n";
        return true;
    }
    if (!readLine(author, MAX_BOOK_LINE, "Автор: ")) {
        return false;
    }
    if (myStrLen(author) == 0) {
        cout << "Автор не может быть пустым.\n";
        return true;
    }
    int year = readIntInRange("Год издания: ", 1500, 2100);

    if (count == capacity) {
        if (!growLibrary(books, count, capacity)) {
            cout << "Ошибка: не удалось выделить память.\n";
            return true;
        }
    }

    char* titleCopy = copyString(title);
    char* authorCopy = copyString(author);
    if (titleCopy == nullptr || authorCopy == nullptr) {
        delete[] titleCopy;
        delete[] authorCopy;
        cout << "Ошибка: не удалось выделить память.\n";
        return true;
    }

    books[count].title = titleCopy;
    books[count].author = authorCopy;
    books[count].year = year;
    count++;

    cout << "Книга добавлена.\n";
    return true;
}

void showBooks(const Book* books, int count) {
    if (count == 0) {
        cout << "Книг пока нет.\n";
        return;
    }
    cout << "Список книг:\n";
    for (int i = 0; i < count; i++) {
        cout << i + 1 << ") " << books[i].title << " - " << books[i].author
             << ", " << books[i].year << " г.\n";
    }
}

void findBooks(const Book* books, int count) {
    if (count == 0) {
        cout << "Книг пока нет.\n";
        return;
    }
    char text[MAX_BOOK_LINE];
    if (!readLine(text, MAX_BOOK_LINE, "Введите название или автора: ")) {
        return;
    }
    if (myStrLen(text) == 0) {
        cout << "Пустой запрос.\n";
        return;
    }

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (containsText(books[i].title, text) || containsText(books[i].author, text)) {
            cout << i + 1 << ") " << books[i].title << " - " << books[i].author
                 << ", " << books[i].year << " г.\n";
            found++;
        }
    }
    if (found == 0) {
        cout << "Ничего не найдено.\n";
    }
}

void showBooksByAuthor(const Book* books, int count) {
    if (count == 0) {
        cout << "Книг пока нет.\n";
        return;
    }
    char author[MAX_BOOK_LINE];
    if (!readLine(author, MAX_BOOK_LINE, "Введите автора: ")) {
        return;
    }
    if (myStrLen(author) == 0) {
        cout << "Пустой запрос.\n";
        return;
    }

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (containsText(books[i].author, author)) {
            cout << books[i].title << ", " << books[i].year << " г.\n";
            found++;
        }
    }
    if (found == 0) {
        cout << "Книг этого автора нет.\n";
    }
}
void deleteBook(Book*& books, int& count) {
    if (count == 0) {
        cout << "Книг пока нет.\n";
        return;
    }
    showBooks(books, count);
    int number = readIntInRange("Номер книги для удаления: ", 1, count);
    int index = number - 1;

    delete[] books[index].title;
    delete[] books[index].author;
    for (int i = index; i < count - 1; i++) {
        books[i] = books[i + 1];
    }
    count--;
    cout << "Книга удалена.\n";
}
void sortBooksByYear(Book* books, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (books[j].year > books[j + 1].year) {
                Book temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }
}

void freeLibrary(Book*& books, int& count, int& capacity) {
    for (int i = 0; i < count; i++) {
        delete[] books[i].title;
        delete[] books[i].author;
    }
    delete[] books;
    books = nullptr;
    count = 0;
    capacity = 0;
}

void task5() {
    cout << "\n--- Задача 5. Система управления библиотекой книг ---\n";

    int capacity = 4;
    Book* books = new (nothrow) Book[capacity];
    if (books == nullptr) {
        cout << "Ошибка: не удалось выделить память.\n";
        return;
    }
    int count = 0;

    while (true) {
        cout << "\n1. Добавить книгу\n";
        cout << "2. Показать все книги\n";
        cout << "3. Найти книгу по названию или автору\n";
        cout << "4. Показать книги автора\n";
        cout << "5. Удалить книгу\n";
        cout << "6. Сортировать по году издания\n";
        cout << "0. Завершить задачу\n";
        int choice = readIntInRange("Выберите действие: ", 0, 6);

        if (choice == 0) {
            break;
        }

        if (choice == 1) {
            if (!addBook(books, count, capacity)) {
                break;
            }
        } else if (choice == 2) {
            showBooks(books, count);
        } else if (choice == 3) {
            findBooks(books, count);
        } else if (choice == 4) {
            showBooksByAuthor(books, count);
        } else if (choice == 5) {
            deleteBook(books, count);
        } else if (choice == 6) {
            sortBooksByYear(books, count);
            cout << "Книги отсортированы по году издания.\n";
        }
    }

    freeLibrary(books, count, capacity);
}
// Меню
void runWithRepeat(void (*task)()) {
    while (true) {
        task();
        cout << "\nЗадача завершена.\n";
        cout << "1. Выполнить задачу еще раз\n";
        cout << "2. Вернуться в главное меню\n";
        int action = readIntInRange("Выберите действие: ", 1, 2);

        if (action == 2) {
            break;
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    if (GetOEMCP() != CP_UTF8) {
        SetConsoleCP(GetOEMCP());
    }
#endif
    srand((unsigned)time(nullptr));
    int choice;
    do {
        cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 4 ===\n";
        cout << "1. Задача 1. Анализатор успеваемости группы\n";
        cout << "2. Задача 2. Умный калькулятор с историей операций\n";
        cout << "3. Задача 3. Детектор палиндромов и анаграмм\n";
        cout << "4. Задача 4. Транспонирование матрицы произвольного размера\n";
        cout << "5. Задача 5. Система управления библиотекой книг\n";
        cout << "0. Выход\n";
        choice = readIntInRange("Выберите задачу: ", 0, 5);
        switch (choice) {
            case 1:
                runWithRepeat(task1);
                break;
            case 2:
                runWithRepeat(task2);
                break;
            case 3:
                runWithRepeat(task3);
                break;
            case 4:
                runWithRepeat(task4);
                break;
            case 5:
                runWithRepeat(task5);
                break;
        }
    } while (choice != 0);
    cout << "Программа завершена.\n";
    return 0;
}
