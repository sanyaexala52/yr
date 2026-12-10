#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <random>
#include <thread>
#include <chrono>
#include <limits>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#include <conio.h> // Для _kbhit() и _getch()
#define CLEAR "cls"
#else
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#define CLEAR "clear"
#endif

using namespace std;

// ==========================================
// СИСТЕМА ДИЗАЙНА И АНИМАЦИЙ
// ==========================================
namespace UI {
    const string RESET = "\033[0m";
    const string BOLD = "\033[1m";
    const string RED = "\033[31m";
    const string GREEN = "\033[32m";
    const string YELLOW = "\033[33m";
    const string BLUE = "\033[34m";
    const string MAGENTA = "\033[35m";
    const string CYAN = "\033[36m";
    const string WHITE = "\033[37m";

    void clear() { system(CLEAR); }
    void sleep_ms(int ms) { this_thread::sleep_for(chrono::milliseconds(ms)); }

    // Эффект печатной машинки
    void typewriter(const string& text, int delay_ms = 30) {
        for (char c : text) {
            cout << c << flush;
            if (c != ' ' && c != '\n') sleep_ms(delay_ms);
        }
    }

    // Кроссплатформенная проверка нажатия клавиши (без Enter)
    #ifdef _WIN32
    bool kbhit() { return _kbhit(); }
    char getch() { return _getch(); }
    #else
    bool kbhit() {
        struct termios oldt, newt;
        int ch;
        int oldf;
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
        fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
        ch = getchar();
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        if(ch != EOF) { ungetc(ch, stdin); return true; }
        return false;
    }
    char getch() {
        char buf = 0;
        struct termios old = {0};
        if (tcgetattr(0, &old) < 0) perror("tcsetattr()");
        old.c_lflag &= ~ICANON;
        old.c_lflag &= ~ECHO;
        old.c_cc[VMIN] = 1;
        old.c_cc[VTIME] = 0;
        if (tcsetattr(0, TCSANOW, &old) < 0) perror("tcsetattr ICANON");
        if (read(0, &buf, 1) < 0) perror("read()");
        old.c_lflag |= ICANON;
        old.c_lflag |= ECHO;
        if (tcsetattr(0, TCSADRAIN, &old) < 0) perror("tcsetattr ~ICANON");
        return buf;
    }
    #endif

    void printHeader(const string& title) {
        int width = 50;
        cout << CYAN << string(width, '=') << "\n";
        int titleLen = title.length();
        int pad = (width > titleLen) ? (width - titleLen) / 2 : 0;
        cout << string(pad, ' ') << BOLD << WHITE << title << RESET << CYAN << "\n";
        cout << string(width, '=') << RESET << "\n\n";
    }

    void printDivider() { cout << CYAN << string(50, '-') << RESET << "\n"; }
    
    void loadingAnimation(const string& text) {
        cout << text;
        for (int i = 0; i < 3; ++i) { cout << "." << flush; sleep_ms(200); }
        cout << "\n";
    }
}

// ==========================================
// ЗАДАНИЕ 1: Игра «Взлом замка»
// ==========================================
void task1_CodeBreaker() {
    UI::clear();
    UI::printHeader("СИСТЕМА БЕЗОПАСНОСТИ: ВЗЛОМ ЗАМКА");

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distr(1, 100);
    int secretCode = distr(gen);
    int attempts = 7;
    int guess;

    UI::typewriter(UI::YELLOW + ">> Инициализация протокола взлома...\n" + UI::RESET, 20);
    UI::loadingAnimation(">> Сканирование защищенного периметра");
    UI::typewriter(UI::WHITE + ">> Код доступа сгенерирован (1-100). У вас 7 попыток.\n\n" + UI::RESET, 10);

    for (int i = 0; i < attempts; ++i) {
        cout << UI::CYAN << "[" << (i + 1) << "/7] Введите код: " << UI::RESET;
        cin >> guess;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << UI::RED << "[-] ОШИБКА ВВОДА. Введите число.\n" << UI::RESET;
            i--; 
            continue;
        }

        // Анимация сканирования
        UI::loadingAnimation(UI::BLUE + "Проверка кода" + UI::RESET);

        if (guess == secretCode) {
            cout << "\n" << UI::GREEN << UI::BOLD;
            UI::typewriter(">>> ДОСТУП РАЗРЕШЕН. ЗАМОК ВЗЛОМАН! <<<\n", 40);
            cout << "Код: " << secretCode << UI::RESET << "\n\n";
            return;
        } else if (guess < secretCode) {
            cout << UI::RED << "[-] ОШИБКА. Загаданное число БОЛЬШЕ.\n" << UI::RESET;
        } else {
            cout << UI::RED << "[-] ОШИБКА. Загаданное число МЕНЬШЕ.\n" << UI::RESET;
        }
    }

    cout << "\n" << UI::RED << UI::BOLD;
    UI::typewriter(">>> ТРЕВОГА. ПОПЫТКИ ЗАКОНЧИЛИСЬ. СИСТЕМА ЗАБЛОКИРОВАНА. <<<\n", 40);
    cout << "Истинный код был: " << secretCode << UI::RESET << "\n\n";
}

// ==========================================
// ЗАДАНИЕ 2: Интеллект противника
// ==========================================
void drawHealthBar(int current, int max, const string& name, const string& color) {
    int width = 20;
    int filled = (current * width) / max;
    if (filled < 0) filled = 0;
    cout << UI::BOLD << name << UI::RESET << " [";
    cout << color;
    for (int i = 0; i < width; ++i) {
        if (i < filled) cout << "█";
        else cout << " ";
    }
    cout << UI::RESET << "] " << current << "/" << max << "\n";
}

void task2_AI() {
    UI::clear();
    UI::printHeader("БОЕВАЯ АРЕНА: СХВАТКА С ИИ");

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dmgP(10, 20), healP(10, 15);
    uniform_int_distribution<> dmgE(8, 18), healE(8, 15);
    uniform_int_distribution<> chance(0, 99);

    int hpE = 100, hpP = 100;
    int turn = 1; 

    UI::typewriter(UI::YELLOW + "Противник активирован. Приготовьтесь к бою!\n\n" + UI::RESET, 30);

    while (hpE > 0 && hpP > 0) {
        UI::clear();
        UI::printHeader("БОЕВАЯ АРЕНА: СХВАТКА С ИИ");
        drawHealthBar(hpP, 100, "ВЫ  ", UI::GREEN);
        drawHealthBar(hpE, 100, "ВРАГ", UI::RED);
        UI::printDivider();

        if (turn == 1) {
            cout << UI::CYAN << "Ваш ход:\n" << UI::RESET;
            cout << " [1] " << UI::RED << "Атаковать" << UI::RESET << " (10-20 урона)\n";
            cout << " [2] " << UI::GREEN << "Лечиться " << UI::RESET << " (10-15 HP)\n";
            cout << " [3] " << UI::YELLOW << "Пропустить" << UI::RESET << "\n";
            cout << "Выбор: ";
            
            int choice;
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                choice = 3;
            }

            if (choice == 1) {
                cout << UI::YELLOW << "\nПодготовка удара";
                UI::loadingAnimation("");
                int dmg = dmgP(gen);
                hpE -= dmg;
                
                // Анимация урона (мигание)
                cout << UI::RED << "\r>> КРИТИЧЕСКИЙ УДАР! -" << dmg << " HP!          \n" << UI::RESET;
                UI::sleep_ms(500);
                cout << UI::GREEN << ">> Вы наносите удар на " << dmg << " урона!" << UI::RESET << "\n";
            } else if (choice == 2) {
                cout << UI::GREEN << "\nПрименение нано-аптечки";
                UI::loadingAnimation("");
                int heal = healP(gen);
                hpP += heal;
                if (hpP > 100) hpP = 100;
                cout << UI::GREEN << ">> Вы восстанавливаете " << heal << " HP." << UI::RESET << "\n";
            } else {
                cout << UI::YELLOW << "\n>> Вы пропускаете ход." << UI::RESET << "\n";
            }
            turn = 2;
        } else {
            cout << UI::RED << ">> Враг обдумывает ход";
            UI::loadingAnimation("");
            
            int action = 0; 
            if (hpE < 25) action = 2; 
            else {
                if (chance(gen) < 30) action = 3;
                else action = 1;
            }

            if (action == 1) {
                cout << UI::RED << ">> ВРАГ АТАКУЕТ!\n" << UI::RESET;
                UI::sleep_ms(300);
                int dmg = dmgE(gen);
                hpP -= dmg;
                
                // Анимация тряски (имитация)
                for(int i=0; i<3; i++) {
                    cout << UI::RED << ">> ВАС УДАРИЛИ! -" << dmg << " HP!          \n" << UI::RESET;
                    UI::sleep_ms(100);
                    cout << "\r                                               \r";
                    UI::sleep_ms(100);
                }
                cout << UI::RED << ">> Вы получаете " << dmg << " урона." << UI::RESET << "\n";
            } else if (action == 2) {
                int heal = healE(gen);
                hpE += heal;
                if (hpE > 100) hpE = 100;
                cout << UI::MAGENTA << ">> Противник использует аптечку (+" << heal << " HP)." << UI::RESET << "\n";
            } else {
                cout << UI::BLUE << ">> Противник ставит энергетический щит." << UI::RESET << "\n";
            }
            turn = 1;
        }
        UI::sleep_ms(1500);
    }

    UI::clear();
    if (hpE <= 0) {
        cout << UI::GREEN << UI::BOLD;
        UI::typewriter("ВЫ ПОБЕДИЛИ! ВРАГ ПОВЕРЖЕН!\n", 50);
    } else {
        cout << UI::RED << UI::BOLD;
        UI::typewriter("ВЫ ПРОИГРАЛИ... СИСТЕМА УНИЧТОЖЕНА.\n", 50);
    }
    UI::sleep_ms(2000);
}

// ==========================================
// ЗАДАНИЕ 3: Генератор лабиринта (С анимацией ходьбы)
// ==========================================
const int W = 15;
const int H = 15;

void printMaze(const vector<vector<char>>& maze, int px, int py) {
    cout << UI::CYAN << "╔";
    for (int i = 0; i < W * 2 - 1; ++i) cout << "═";
    cout << "╗\n";

    for (int y = 0; y < H; ++y) {
        cout << UI::CYAN << "║" << UI::RESET;
        for (int x = 0; x < W; ++x) {
            if (x == px && y == py) {
                cout << UI::GREEN << UI::BOLD << "P" << UI::RESET << " ";
            } else if (maze[y][x] == '#') {
                cout << UI::BLUE << "██" << UI::RESET;
            } else if (maze[y][x] == 'E') {
                cout << UI::MAGENTA << UI::BOLD << "E" << UI::RESET << " ";
            } else {
                cout << UI::WHITE << ". " << UI::RESET;
            }
        }
        cout << UI::CYAN << "║\n" << UI::RESET;
    }

    cout << UI::CYAN << "╚";
    for (int i = 0; i < W * 2 - 1; ++i) cout << "═";
    cout << "╝\n" << UI::RESET;
}

void task3_Maze() {
    UI::clear();
    random_device rd;
    mt19937 gen(rd());

    vector<vector<char>> maze(H, vector<char>(W, '#'));
    int startX = 1, startY = 1;
    maze[startY][startX] = '.';

    vector<pair<int, int>> stack;
    stack.push_back({startX, startY});

    int dx[] = {0, 0, 2, -2};
    int dy[] = {2, -2, 0, 0};

    // Генерация лабиринта
    while (!stack.empty()) {
        int cx = stack.back().first;
        int cy = stack.back().second;
        vector<int> dirs = {0, 1, 2, 3};
        shuffle(dirs.begin(), dirs.end(), gen); 

        bool moved = false;
        for (int dir : dirs) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];
            if (nx > 0 && nx < W - 1 && ny > 0 && ny < H - 1 && maze[ny][nx] == '#') {
                maze[cy + dy[dir]/2][cx + dx[dir]/2] = '.';
                maze[ny][nx] = '.';
                stack.push_back({nx, ny});
                moved = true;
                break;
            }
        }
        if (!moved) stack.pop_back();
    }

    maze[H - 2][W - 2] = 'E';
    int px = 1, py = 1;

    // Игровой цикл с анимацией (без нажатия Enter)
    while (true) {
        UI::clear();
        UI::printHeader("КВАНТОВЫЙ ЛАБИРИНТ");
        cout << "Управление: " << UI::GREEN << "WASD" << UI::RESET << " (Движение), " 
             << UI::RED << "Q" << UI::RESET << " (Выход)\n\n";
             
        printMaze(maze, px, py);

        if (maze[py][px] == 'E') {
            cout << "\n" << UI::MAGENTA << UI::BOLD;
            UI::typewriter(">>> ВЫ НАШЛИ ВЫХОД! МИССИЯ ВЫПОЛНЕНА. <<<\n", 30);
            UI::sleep_ms(2000);
            break;
        }

        // Ждем нажатия клавиши, не блокируя поток
        if (UI::kbhit()) {
            char move = toupper(UI::getch());
            
            if (move == 'Q') break;

            int nx = px, ny = py;
            if (move == 'W') ny--;
            else if (move == 'S') ny++;
            else if (move == 'A') nx--;
            else if (move == 'D') nx++;
            else continue;

            if (nx >= 0 && nx < W && ny >= 0 && ny < H && maze[ny][nx] != '#') {
                px = nx;
                py = ny;
                // Небольшая задержка, чтобы анимация шага была видна
                UI::sleep_ms(30); 
            } else {
                // Анимация удара об стену
                cout << "\a"; // Звуковой сигнал
                UI::sleep_ms(50);
            }
        } else {
            // Предотвращаем 100% загрузку процессора, если клавиша не нажата
            UI::sleep_ms(10);
        }
    }
}

// ==========================================
// ГЛАВНОЕ МЕНЮ
// ==========================================
int main() {
    #ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
    #endif

    int choice;
    while (true) {
        UI::clear();
        UI::printHeader("ИНТЕРАКТИВНЫЙ СБОРНИК ИГР v6.0 (ANIMATED)");
        
        cout << "  " << UI::CYAN << "[1]" << UI::RESET << " Взлом замка (Логика)\n";
        cout << "  " << UI::CYAN << "[2]" << UI::RESET << " Битва с ИИ    (Стратегия)\n";
        cout << "  " << UI::CYAN << "[3]" << UI::RESET << " Квантовый лабиринт (Поиск)\n";
        cout << "  " << UI::RED  << "[0]" << UI::RESET << " Выход из системы\n\n";
        
        cout << UI::YELLOW << "Выберите модуль: " << UI::RESET;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        switch (choice) {
            case 1: task1_CodeBreaker(); break;
            case 2: task2_AI(); break;
            case 3: task3_Maze(); break;
            case 0: 
                UI::clear();
                cout << UI::GREEN << "Завершение работы. До связи!\n" << UI::RESET;
                return 0;
            default: 
                cout << UI::RED << "\nОшибка ввода. Нажмите Enter для повтора..." << UI::RESET;
                cin.ignore();
                cin.get();
                break;
        }
        
        if (choice >= 1 && choice <= 3) {
            cout << "\n" << UI::YELLOW << "Нажмите Enter, чтобы вернуться в меню..." << UI::RESET;
            cin.ignore();
            cin.get();
        }
    }
    return 0;
}