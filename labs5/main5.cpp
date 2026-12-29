#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <iomanip>
#ifdef _WIN32
#include <windows.h>
#endif 

using namespace std;
#ifdef _WIN32
string toUtf8(const string& text) {
    DWORD mode;
    if (!GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &mode)) {
        return text; 
    }
    UINT cp = GetConsoleCP();
    if (cp == CP_UTF8 || text.empty()) {
        return text;
    }
    int wideLen = MultiByteToWideChar(cp, 0, text.c_str(), (int)text.size(), nullptr, 0);
    if (wideLen <= 0) {
        return text;
    }
    wstring wide(wideLen, L'\0');
    MultiByteToWideChar(cp, 0, text.c_str(), (int)text.size(), &wide[0], wideLen);
    int utfLen = WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), wideLen, nullptr, 0, nullptr, nullptr);
    if (utfLen <= 0) {
        return text;
    }
    string result(utfLen, '\0');
    WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), wideLen, &result[0], utfLen, nullptr, nullptr);
    return result;
}
#endif
string readLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) {
        cout << "\nКонец ввода.\n";
        exit(0);
    }
#ifdef _WIN32
    s = toUtf8(s);
#endif
    return s;
}
int readInt(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t pos = 0;
            int value = stoi(s, &pos);
            while (pos < s.size() && isspace((unsigned char)s[pos])) pos++;
            if (pos == s.size()) return value;
        } catch (...) {
        }
        cout << "Ошибка: нужно ввести целое число.\n";
    }
}
double readDouble(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t pos = 0;
            double value = stod(s, &pos);
            while (pos < s.size() && isspace((unsigned char)s[pos])) pos++;
            if (pos == s.size()) return value;
        } catch (...) {
        }
        cout << "Ошибка: нужно ввести число.\n";
    }
}
//Задача 1. Погодная станция
void checkTemperature(double t) {
    if (t < -60.0 || t > 60.0)
        throw out_of_range("температура " + to_string(t) + " вне диапазона -60..60");
}
void taskWeather() {
    cout << "\n=== Задача 1. Погодная станция ===\n";

    int weeks = 0;
    while (weeks < 1 || weeks > 52) {
        weeks = readInt("Введите количество недель (1..52): ");
        if (weeks < 1 || weeks > 52)
            cout << "Нужно число от 1 до 52.\n";
    }
    vector<vector<double>> temps(weeks, vector<double>(7));
    for (int w = 0; w < weeks; w++) {
        for (int d = 0; d < 7; d++) {
            bool ok = false;
            while (!ok) {
                double t = -65.0 + rand() % 131;
                try {
                    checkTemperature(t);
                    temps[w][d] = t;
                    ok = true;
                } catch (const exception& e) {
                    cout << "Неделя " << w + 1 << ", день " << d + 1
                         << ": " << e.what() << " - генерируем заново\n";
                }
            }
        }
    }
    cout << fixed << setprecision(1);
    cout << "\nТемпературы по дням:\n";
    cout << "Неделя |    Д1    Д2    Д3    Д4    Д5    Д6    Д7\n";
    for (int w = 0; w < weeks; w++) {
        cout << setw(6) << w + 1 << " |";
        for (int d = 0; d < 7; d++)
            cout << setw(6) << temps[w][d];
        cout << "\n";
    }
    map<string, double> avgTemp;
    for (int w = 0; w < weeks; w++) {
        double sum = 0;
        for (double t : temps[w]) sum += t;
        avgTemp["Неделя " + to_string(w + 1)] = sum / 7.0;
    }

    cout << "\nСредняя температура по неделям:\n";
    for (const auto& p : avgTemp) {
        cout << p.first << ": " << p.second << "\n";
    }

    auto coldest = min_element(avgTemp.begin(), avgTemp.end(),
        [](const pair<const string, double>& a, const pair<const string, double>& b) {
            return a.second < b.second;
        });
    auto warmest = max_element(avgTemp.begin(), avgTemp.end(),
        [](const pair<const string, double>& a, const pair<const string, double>& b) {
            return a.second < b.second;
        });

    cout << "\nСамая холодная неделя: " << coldest->first
         << " (" << coldest->second << ")\n";
    cout << "Самая теплая неделя: " << warmest->first
         << " (" << warmest->second << ")\n";
    for (int w = 0; w < weeks; w++)
        sort(temps[w].begin(), temps[w].end());
    cout << "\nТемпературы по неделям (по возрастанию):\n";
    cout << "Неделя |    Д1    Д2    Д3    Д4    Д5    Д6    Д7\n";
    for (int w = 0; w < weeks; w++) {
        cout << setw(6) << w + 1 << " |";
        for (int d = 0; d < 7; d++)
            cout << setw(6) << temps[w][d];
        cout << "\n";
    }
}
//Задача 2. Голосование за фильм 
void taskMovieVoting() {
    cout << "\n=== Задача 2. Голосование за фильм ===\n";
    map<string, double> ratings; 
    map<string, int> votes;      
    int people = 0;
    while (people <= 0) {
        people = readInt("Сколько человек голосует? ");
        if (people <= 0) cout << "Число должно быть больше нуля.\n";
    }
    for (int i = 0; i < people; i++) {
        cout << "\nГолос № " << i + 1 << ":\n";
        string title;
        while (title.empty())
            title = readLine("  Название фильма: ");
        int mark = 0;
        while (mark < 1 || mark > 10) {
            mark = readInt("  Оценка (1..10): ");
            if (mark < 1 || mark > 10)
                cout << "  Оценка должна быть от 1 до 10.\n";
        }
        double old = ratings.count(title) ? ratings[title] : 0.0;
        votes[title]++;
        ratings[title] = (old * (votes[title] - 1) + mark) / votes[title];
    }
    cout << "\nВсе фильмы:\n";
    for (const auto& p : ratings) {
        cout << p.first << " - средняя оценка " << fixed << setprecision(2) << p.second
             << ", голосов: " << votes[p.first] << "\n";
    }
    vector<pair<string, double>> sorted(ratings.begin(), ratings.end());
    sort(sorted.begin(), sorted.end(),
        [](const pair<string, double>& a, const pair<string, double>& b) {
            return a.second > b.second;
        });
    cout << "\nФильмы от лучшего к худшему:\n";
    for (const auto& p : sorted)
        cout << p.first << " - " << p.second << "\n";

    int n = sorted.size();
    int top = min(3, n);

    cout << "\nТоп-3 лучших фильма:\n";
    for (int i = 0; i < top; i++)
        cout << i + 1 << ". " << sorted[i].first << " (" << sorted[i].second << ")\n";

    cout << "\nТоп-3 худших фильма:\n";
    for (int i = 0; i < top; i++) {
        const auto& p = sorted[n - 1 - i];
        cout << i + 1 << ". " << p.first << " (" << p.second << ")\n";
    }
    string name = readLine("\nВведите название фильма для поиска: ");
    auto it = find_if(sorted.begin(), sorted.end(),
        [&name](const pair<string, double>& p) {
            return p.first == name;
        });

    if (it != sorted.end())
        cout << "Фильм найден: " << it->first << ", средняя оценка " << it->second << "\n";
    else
        cout << "Фильм \"" << name << "\" не найден.\n";
}
//Задача 3. Музыкальный плейлист
struct Track {
    string title;
    string artist;
    int duration; 
    string genre;
};
void printTrack(const Track& t) {
    cout << t.title << " | " << t.artist << " | "
         << t.duration << " сек | " << t.genre << "\n";
}
void printPlaylist(const vector<Track>& playlist, const string& header) {
    cout << "\n" << header << "\n";
    for (const Track& t : playlist)
        printTrack(t);
}
void taskPlaylist() {
    cout << "\n=== Задача 3. Музыкальный плейлист ===\n";
    vector<Track> playlist;
    int count = 0;
    while (count <= 0) {
        count = readInt("Сколько треков добавить? ");
        if (count <= 0) cout << "Число должно быть больше нуля.\n";
    }

    for (int i = 0; i < count; i++) {
        cout << "\nТрек № " << i + 1 << ":\n";
        Track t;
        while (t.title.empty())
            t.title = readLine("  Название: ");
        while (t.artist.empty())
            t.artist = readLine("  Исполнитель: ");
        t.duration = 0;
        while (t.duration <= 0) {
            t.duration = readInt("  Длительность в секундах: ");
            if (t.duration <= 0) cout << "  Длительность должна быть больше нуля.\n";
        }
        while (t.genre.empty())
            t.genre = readLine("  Жанр: ");

        playlist.push_back(t);
    }
    printPlaylist(playlist, "Весь плейлист:");

    sort(playlist.begin(), playlist.end(),
        [](const Track& a, const Track& b) {
            return a.duration < b.duration;
        });
    printPlaylist(playlist, "Плейлист по длительности (по возрастанию):");
    sort(playlist.begin(), playlist.end(),
        [](const Track& a, const Track& b) {
            return a.artist < b.artist;
        });
    printPlaylist(playlist, "Плейлист по исполнителю (по алфавиту):");
    string name = readLine("\nВведите название трека для поиска: ");
    auto it = find_if(playlist.begin(), playlist.end(),
        [&name](const Track& t) {
            return t.title == name;
        });
    if (it != playlist.end()) {
        cout << "Трек найден: ";
        printTrack(*it);
    } else {
        cout << "Трек \"" << name << "\" не найден.\n";
    }

    int longTracks = count_if(playlist.begin(), playlist.end(),
        [](const Track& t) {
            return t.duration > 300;
        });
    cout << "\nТреков длиннее 5 минут: " << longTracks << "\n";

    int total = 0;
    for (const Track& t : playlist) total += t.duration;
    int hours = total / 3600;
    int minutes = (total % 3600) / 60;
    int seconds = total % 60;
    cout << "Общая длительность плейлиста: "
         << hours << ":" << setfill('0') << setw(2) << minutes
         << ":" << setw(2) << seconds << setfill(' ') << "\n";
}
//Задача 4. Расписание поездов 
struct Train {
    string number;
    string from;
    string to;
    string time; 
};
int timeToMinutes(const string& time) {
    if (time.size() != 5 || time[2] != ':')
        throw invalid_argument("неверный формат времени, нужно чч:мм");

    for (int i : {0, 1, 3, 4}) {
        if (!isdigit((unsigned char)time[i]))
            throw invalid_argument("время должно состоять из цифр и двоеточия");
    }

    int h = stoi(time.substr(0, 2));
    int m = stoi(time.substr(3, 2));

    if (h < 0 || h > 23)
        throw invalid_argument("часы должны быть от 00 до 23");
    if (m < 0 || m > 59)
        throw invalid_argument("минуты должны быть от 00 до 59");

    return h * 60 + m;
}
void taskTrains() {
    cout << "\n=== Задача 4. Расписание поездов ===\n";

    vector<Train> trains;
    int count = 0;
    while (count <= 0) {
        count = readInt("Сколько поездов добавить? ");
        if (count <= 0) cout << "Число должно быть больше нуля.\n";
    }

    for (int i = 0; i < count; i++) {
        cout << "\nПоезд № " << i + 1 << ":\n";
        Train t;
        while (t.number.empty())
            t.number = readLine("  Номер поезда: ");
        while (t.from.empty())
            t.from = readLine("  Станция отправления: ");
        while (t.to.empty())
            t.to = readLine("  Станция назначения: ");
        t.time = readLine("  Время отправления (чч:мм): ");
        try {
            timeToMinutes(t.time);
            trains.push_back(t);
            cout << "  Поезд добавлен.\n";
        } catch (const exception& e) {
            cout << "  Поезд не добавлен: " << e.what() << "\n";
        }
    }
    if (trains.empty()) {
        cout << "\nРасписание пустое.\n";
        return;
    }
    auto printTrains = [](const vector<Train>& list, const string& header) {
        cout << "\n" << header << "\n";
        for (const Train& t : list) {
            cout << t.number << " | " << t.from << " -> "
                 << t.to << " | " << t.time << "\n";
        }
    };
    printTrains(trains, "Все поезда:");
    sort(trains.begin(), trains.end(),
        [](const Train& a, const Train& b) {
            return timeToMinutes(a.time) < timeToMinutes(b.time);
        });
    printTrains(trains, "Поезда по времени отправления:");
    map<string, int> stationCount;
    for (const Train& t : trains)
        stationCount[t.to]++;
    cout << "\nСтатистика по станциям назначения:\n";
    for (const auto& p : stationCount)
        cout << p.first << ": " << p.second << " поезд(ов)\n";
}
//Меню 
void runWithRepeat(void (*task)()) {
    while (true) {
        task();

        cout << "\nЗадача завершена.\n";
        int action = 0;
        while (action != 1 && action != 2) {
            cout << "1. Выполнить задачу еще раз\n";
            cout << "2. Вернуться в главное меню\n";
            action = readInt("Выберите действие: ");
            if (action != 1 && action != 2)
                cout << "Введите 1 или 2.\n";
        }

        if (action == 2) break;
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    if (GetOEMCP() != CP_UTF8) {
        SetConsoleCP(GetOEMCP());
    }
#endif
    srand(time(0));


    while (true) {
        cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 5 ===\n";
        cout << "1. Задача 1. Погодная станция\n";
        cout << "2. Задача 2. Голосование за фильм\n";
        cout << "3. Задача 3. Музыкальный плейлист\n";
        cout << "4. Задача 4. Расписание поездов\n";
        cout << "0. Выход\n";

        int choice = readInt("Выберите задачу: ");

        switch (choice) {
            case 0:
                cout << "Выход из программы.\n";
                return 0;
            case 1:
                runWithRepeat(taskWeather);
                break;
            case 2:
                runWithRepeat(taskMovieVoting);
                break;
            case 3:
                runWithRepeat(taskPlaylist);
                break;
            case 4:
                runWithRepeat(taskTrains);
                break;
            default:
                cout << "Такого пункта меню нет.\n";
        }
    }
}
