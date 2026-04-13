#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <string>
#include <vector>

// Структура для пользователя
struct User {
    wchar_t name[50];
    wchar_t password[50];
    wchar_t city[50];
    int age;
    bool games;
    bool books;
    bool music;
    bool sport;
};

// Структура для анкеты
struct Profile {
    wchar_t name[50];
    wchar_t city[50];
    int age;
    bool games;
    bool books;
    bool music;
    bool sport;
};

// Глобальные переменные
HWND hMainWnd, hLoginBtn, hRegisterBtn, hBackBtn;
HWND hUsername, hPassword, hLoginSubmit;
HWND hRegName, hRegPass, hRegPassConfirm;
HWND hCity, hAge;
HWND hGames, hBooks, hMusic, hSport;
HWND hRegSubmit, hStatus;

// Элементы для страницы анкет
HWND hProfileList, hProfileView, hNextBtn, hPrevBtn;
HWND hProfileName, hProfileCity, hProfileAge, hProfileInterests;
int currentProfileIndex = 0;

bool isLoginMode = false;
bool isRegisterMode = false;
bool isProfilesMode = false;

// База данных пользователей
std::vector<User> users;
User* currentUser = nullptr;

// База анкет (для демо)
std::vector<Profile> profiles;

// Прототипы функций
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
void ShowMainMenu();
void ShowLoginForm();
void ShowRegisterForm();
void ShowProfilesPage();
void UpdateProfileDisplay();
void ShowMessage(const wchar_t* text);
void InitDemoData();

// Точка входа
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) {
    // Инициализация демо-данных
    InitDemoData();

    // Регистрация класса окна
    WNDCLASS wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = L"DatingApp";

    RegisterClass(&wc);

    // Создание главного окна
    hMainWnd = CreateWindow(L"DatingApp", L"Бот для знакомств",
        WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX & ~WS_THICKFRAME,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 600,
        nullptr, nullptr, hInst, nullptr);

    if (!hMainWnd) return 0;

    // Создание кнопок главного меню
    hLoginBtn = CreateWindow(L"BUTTON", L"Войти",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        150, 200, 200, 40, hMainWnd, (HMENU)1, hInst, nullptr);

    hRegisterBtn = CreateWindow(L"BUTTON", L"Регистрация",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        150, 270, 200, 40, hMainWnd, (HMENU)2, hInst, nullptr);

    hBackBtn = CreateWindow(L"BUTTON", L"Назад",
        WS_CHILD | BS_PUSHBUTTON,
        150, 500, 200, 30, hMainWnd, (HMENU)3, hInst, nullptr);

    // Создание полей для входа
    hUsername = CreateWindow(L"EDIT", L"",
        WS_CHILD | WS_BORDER | ES_LEFT,
        150, 150, 200, 25, hMainWnd, nullptr, hInst, nullptr);

    hPassword = CreateWindow(L"EDIT", L"",
        WS_CHILD | WS_BORDER | ES_LEFT | ES_PASSWORD,
        150, 200, 200, 25, hMainWnd, nullptr, hInst, nullptr);

    hLoginSubmit = CreateWindow(L"BUTTON", L"Войти",
        WS_CHILD | BS_PUSHBUTTON,
        150, 250, 200, 30, hMainWnd, (HMENU)4, hInst, nullptr);

    // Создание полей для регистрации
    hRegName = CreateWindow(L"EDIT", L"",
        WS_CHILD | WS_BORDER | ES_LEFT,
        150, 100, 200, 25, hMainWnd, nullptr, hInst, nullptr);

    hRegPass = CreateWindow(L"EDIT", L"",
        WS_CHILD | WS_BORDER | ES_LEFT | ES_PASSWORD,
        150, 140, 200, 25, hMainWnd, nullptr, hInst, nullptr);

    hRegPassConfirm = CreateWindow(L"EDIT", L"",
        WS_CHILD | WS_BORDER | ES_LEFT | ES_PASSWORD,
        150, 180, 200, 25, hMainWnd, nullptr, hInst, nullptr);

    // Город
    hCity = CreateWindow(L"COMBOBOX", L"",
        WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
        150, 220, 200, 200, hMainWnd, nullptr, hInst, nullptr);

    // Добавление городов
    SendMessage(hCity, CB_ADDSTRING, 0, (LPARAM)L"Москва");
    SendMessage(hCity, CB_ADDSTRING, 0, (LPARAM)L"Санкт-Петербург");
    SendMessage(hCity, CB_ADDSTRING, 0, (LPARAM)L"Казань");
    SendMessage(hCity, CB_ADDSTRING, 0, (LPARAM)L"Новосибирск");
    SendMessage(hCity, CB_ADDSTRING, 0, (LPARAM)L"Екатеринбург");
    SendMessage(hCity, CB_SETCURSEL, 0, 0);

    // Возраст
    hAge = CreateWindow(L"COMBOBOX", L"",
        WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
        150, 260, 200, 300, hMainWnd, nullptr, hInst, nullptr);

    for (int i = 18; i <= 60; i++) {
        wchar_t age[4];
        wsprintf(age, L"%d", i);
        SendMessage(hAge, CB_ADDSTRING, 0, (LPARAM)age);
    }
    SendMessage(hAge, CB_SETCURSEL, 0, 0);

    // Интересы
    hGames = CreateWindow(L"BUTTON", L"Игры",
        WS_CHILD | BS_AUTOCHECKBOX,
        150, 300, 100, 25, hMainWnd, nullptr, hInst, nullptr);

    hBooks = CreateWindow(L"BUTTON", L"Книги",
        WS_CHILD | BS_AUTOCHECKBOX,
        250, 300, 100, 25, hMainWnd, nullptr, hInst, nullptr);

    hMusic = CreateWindow(L"BUTTON", L"Музыка",
        WS_CHILD | BS_AUTOCHECKBOX,
        150, 330, 100, 25, hMainWnd, nullptr, hInst, nullptr);

    hSport = CreateWindow(L"BUTTON", L"Спорт",
        WS_CHILD | BS_AUTOCHECKBOX,
        250, 330, 100, 25, hMainWnd, nullptr, hInst, nullptr);

    hRegSubmit = CreateWindow(L"BUTTON", L"Зарегистрироваться",
        WS_CHILD | BS_PUSHBUTTON,
        150, 380, 200, 30, hMainWnd, (HMENU)5, hInst, nullptr);

    hStatus = CreateWindow(L"STATIC", L"Добро пожаловать!",
        WS_CHILD | WS_VISIBLE | SS_CENTER,
        150, 50, 200, 30, hMainWnd, nullptr, hInst, nullptr);

    // Элементы для страницы анкет
    hProfileName = CreateWindow(L"STATIC", L"",
        WS_CHILD | SS_CENTER | WS_BORDER,
        150, 100, 200, 30, hMainWnd, nullptr, hInst, nullptr);

    hProfileCity = CreateWindow(L"STATIC", L"",
        WS_CHILD | SS_CENTER,
        150, 150, 200, 25, hMainWnd, nullptr, hInst, nullptr);

    hProfileAge = CreateWindow(L"STATIC", L"",
        WS_CHILD | SS_CENTER,
        150, 180, 200, 25, hMainWnd, nullptr, hInst, nullptr);

    hProfileInterests = CreateWindow(L"STATIC", L"",
        WS_CHILD | SS_CENTER,
        150, 210, 200, 60, hMainWnd, nullptr, hInst, nullptr);

    hPrevBtn = CreateWindow(L"BUTTON", L"← Предыдущая",
        WS_CHILD | BS_PUSHBUTTON,
        100, 300, 140, 30, hMainWnd, (HMENU)6, hInst, nullptr);

    hNextBtn = CreateWindow(L"BUTTON", L"Следующая →",
        WS_CHILD | BS_PUSHBUTTON,
        260, 300, 140, 30, hMainWnd, (HMENU)7, hInst, nullptr);

    // Изначально показываем главное меню
    ShowMainMenu();

    ShowWindow(hMainWnd, nCmdShow);
    UpdateWindow(hMainWnd);

    // Главный цикл сообщений
    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return msg.wParam;
}

// Инициализация демо-данных
void InitDemoData() {
    // Создаем тестовых пользователей
    User user1 = { L"alex", L"123", L"Москва", 25, true, true, false, true };
    User user2 = { L"maria", L"456", L"Питер", 23, false, true, true, false };
    User user3 = { L"dmitry", L"789", L"Казань", 28, true, false, true, true };

    users.push_back(user1);
    users.push_back(user2);
    users.push_back(user3);

    // Создаем демо-анкеты
    Profile p1 = { L"Анна", L"Москва", 24, false, true, true, false };
    Profile p2 = { L"Максим", L"Москва", 27, true, false, true, true };
    Profile p3 = { L"Елена", L"Питер", 22, true, true, false, false };
    Profile p4 = { L"Сергей", L"Казань", 29, true, false, false, true };
    Profile p5 = { L"Ольга", L"Москва", 26, false, true, true, true };
    Profile p6 = { L"Денис", L"Питер", 25, true, true, true, false };
    Profile p7 = { L"Наталья", L"Новосибирск", 23, false, true, false, true };
    Profile p8 = { L"Иван", L"Екатеринбург", 30, true, false, true, true };

    profiles.push_back(p1);
    profiles.push_back(p2);
    profiles.push_back(p3);
    profiles.push_back(p4);
    profiles.push_back(p5);
    profiles.push_back(p6);
    profiles.push_back(p7);
    profiles.push_back(p8);
}

void ShowMainMenu() {
    isLoginMode = false;
    isRegisterMode = false;
    isProfilesMode = false;

    // Скрываем все
    ShowWindow(hUsername, SW_HIDE);
    ShowWindow(hPassword, SW_HIDE);
    ShowWindow(hLoginSubmit, SW_HIDE);
    ShowWindow(hRegName, SW_HIDE);
    ShowWindow(hRegPass, SW_HIDE);
    ShowWindow(hRegPassConfirm, SW_HIDE);
    ShowWindow(hCity, SW_HIDE);
    ShowWindow(hAge, SW_HIDE);
    ShowWindow(hGames, SW_HIDE);
    ShowWindow(hBooks, SW_HIDE);
    ShowWindow(hMusic, SW_HIDE);
    ShowWindow(hSport, SW_HIDE);
    ShowWindow(hRegSubmit, SW_HIDE);
    ShowWindow(hBackBtn, SW_HIDE);
    ShowWindow(hProfileName, SW_HIDE);
    ShowWindow(hProfileCity, SW_HIDE);
    ShowWindow(hProfileAge, SW_HIDE);
    ShowWindow(hProfileInterests, SW_HIDE);
    ShowWindow(hPrevBtn, SW_HIDE);
    ShowWindow(hNextBtn, SW_HIDE);

    // Показываем главное меню
    ShowWindow(hLoginBtn, SW_SHOW);
    ShowWindow(hRegisterBtn, SW_SHOW);
    SetWindowText(hStatus, L"Добро пожаловать!");
}

void ShowLoginForm() {
    isLoginMode = true;
    isRegisterMode = false;
    isProfilesMode = false;

    ShowWindow(hLoginBtn, SW_HIDE);
    ShowWindow(hRegisterBtn, SW_HIDE);
    ShowWindow(hRegName, SW_HIDE);
    ShowWindow(hRegPass, SW_HIDE);
    ShowWindow(hRegPassConfirm, SW_HIDE);
    ShowWindow(hCity, SW_HIDE);
    ShowWindow(hAge, SW_HIDE);
    ShowWindow(hGames, SW_HIDE);
    ShowWindow(hBooks, SW_HIDE);
    ShowWindow(hMusic, SW_HIDE);
    ShowWindow(hSport, SW_HIDE);
    ShowWindow(hRegSubmit, SW_HIDE);
    ShowWindow(hProfileName, SW_HIDE);
    ShowWindow(hProfileCity, SW_HIDE);
    ShowWindow(hProfileAge, SW_HIDE);
    ShowWindow(hProfileInterests, SW_HIDE);
    ShowWindow(hPrevBtn, SW_HIDE);
    ShowWindow(hNextBtn, SW_HIDE);

    ShowWindow(hUsername, SW_SHOW);
    ShowWindow(hPassword, SW_SHOW);
    ShowWindow(hLoginSubmit, SW_SHOW);
    ShowWindow(hBackBtn, SW_SHOW);

    SetWindowText(hUsername, L"");
    SetWindowText(hPassword, L"");
    SetWindowText(hStatus, L"Вход в систему (alex/123, maria/456, dmitry/789)");

    SetFocus(hUsername);
}

void ShowRegisterForm() {
    isLoginMode = false;
    isRegisterMode = true;
    isProfilesMode = false;

    ShowWindow(hLoginBtn, SW_HIDE);
    ShowWindow(hRegisterBtn, SW_HIDE);
    ShowWindow(hUsername, SW_HIDE);
    ShowWindow(hPassword, SW_HIDE);
    ShowWindow(hLoginSubmit, SW_HIDE);
    ShowWindow(hProfileName, SW_HIDE);
    ShowWindow(hProfileCity, SW_HIDE);
    ShowWindow(hProfileAge, SW_HIDE);
    ShowWindow(hProfileInterests, SW_HIDE);
    ShowWindow(hPrevBtn, SW_HIDE);
    ShowWindow(hNextBtn, SW_HIDE);

    ShowWindow(hRegName, SW_SHOW);
    ShowWindow(hRegPass, SW_SHOW);
    ShowWindow(hRegPassConfirm, SW_SHOW);
    ShowWindow(hCity, SW_SHOW);
    ShowWindow(hAge, SW_SHOW);
    ShowWindow(hGames, SW_SHOW);
    ShowWindow(hBooks, SW_SHOW);
    ShowWindow(hMusic, SW_SHOW);
    ShowWindow(hSport, SW_SHOW);
    ShowWindow(hRegSubmit, SW_SHOW);
    ShowWindow(hBackBtn, SW_SHOW);

    SetWindowText(hRegName, L"");
    SetWindowText(hRegPass, L"");
    SetWindowText(hRegPassConfirm, L"");
    SetWindowText(hStatus, L"Регистрация нового пользователя");

    SetFocus(hRegName);
}

void ShowProfilesPage() {
    isLoginMode = false;
    isRegisterMode = false;
    isProfilesMode = true;

    ShowWindow(hLoginBtn, SW_HIDE);
    ShowWindow(hRegisterBtn, SW_HIDE);
    ShowWindow(hUsername, SW_HIDE);
    ShowWindow(hPassword, SW_HIDE);
    ShowWindow(hLoginSubmit, SW_HIDE);
    ShowWindow(hRegName, SW_HIDE);
    ShowWindow(hRegPass, SW_HIDE);
    ShowWindow(hRegPassConfirm, SW_HIDE);
    ShowWindow(hCity, SW_HIDE);
    ShowWindow(hAge, SW_HIDE);
    ShowWindow(hGames, SW_HIDE);
    ShowWindow(hBooks, SW_HIDE);
    ShowWindow(hMusic, SW_HIDE);
    ShowWindow(hSport, SW_HIDE);
    ShowWindow(hRegSubmit, SW_HIDE);

    ShowWindow(hProfileName, SW_SHOW);
    ShowWindow(hProfileCity, SW_SHOW);
    ShowWindow(hProfileAge, SW_SHOW);
    ShowWindow(hProfileInterests, SW_SHOW);
    ShowWindow(hPrevBtn, SW_SHOW);
    ShowWindow(hNextBtn, SW_SHOW);
    ShowWindow(hBackBtn, SW_SHOW);

    currentProfileIndex = 0;
    UpdateProfileDisplay();

    wchar_t status[100];
    wsprintf(status, L"Анкеты (всего: %d)", profiles.size());
    SetWindowText(hStatus, status);
}

void UpdateProfileDisplay() {
    if (profiles.empty() || currentProfileIndex >= profiles.size()) return;

    Profile& p = profiles[currentProfileIndex];

    SetWindowText(hProfileName, p.name);

    wchar_t cityText[100];
    wsprintf(cityText, L"Город: %s", p.city);
    SetWindowText(hProfileCity, cityText);

    wchar_t ageText[100];
    wsprintf(ageText, L"Возраст: %d лет", p.age);
    SetWindowText(hProfileAge, ageText);

    wchar_t interests[200] = L"Интересы: ";
    if (p.games) wcscat(interests, L"Игры ");
    if (p.books) wcscat(interests, L"Книги ");
    if (p.music) wcscat(interests, L"Музыка ");
    if (p.sport) wcscat(interests, L"Спорт ");
    SetWindowText(hProfileInterests, interests);

    // Включаем/выключаем кнопки навигации
    EnableWindow(hPrevBtn, currentProfileIndex > 0);
    EnableWindow(hNextBtn, currentProfileIndex < profiles.size() - 1);
}

void ShowMessage(const wchar_t* text) {
    MessageBox(hMainWnd, text, L"Информация", MB_OK);
}

// Оконная процедура
LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);

        // Кнопка "Войти"
        if (id == 1) {
            ShowLoginForm();
        }
        // Кнопка "Регистрация"
        else if (id == 2) {
            ShowRegisterForm();
        }
        // Кнопка "Назад"
        else if (id == 3) {
            if (isProfilesMode) {
                ShowMainMenu();
            }
            else {
                ShowMainMenu();
            }
        }
        // Кнопка "Войти" (подтверждение)
        else if (id == 4) {
            wchar_t username[100], password[100];
            GetWindowText(hUsername, username, 100);
            GetWindowText(hPassword, password, 100);

            if (wcslen(username) == 0 || wcslen(password) == 0) {
                ShowMessage(L"Введите имя и пароль!");
                return 0;
            }

            // Ищем пользователя
            currentUser = nullptr;
            for (auto& user : users) {
                if (wcscmp(user.name, username) == 0 && wcscmp(user.password, password) == 0) {
                    currentUser = &user;
                    break;
                }
            }

            if (currentUser) {
                wchar_t msg[200];
                wsprintf(msg, L"Добро пожаловать, %s!", username);
                ShowMessage(msg);
                ShowProfilesPage();
            }
            else {
                ShowMessage(L"Неверное имя или пароль!");
            }
        }
        // Кнопка "Зарегистрироваться"
        else if (id == 5) {
            wchar_t name[100], pass[100], pass2[100];

            GetWindowText(hRegName, name, 100);
            GetWindowText(hRegPass, pass, 100);
            GetWindowText(hRegPassConfirm, pass2, 100);

            if (wcslen(name) == 0) {
                ShowMessage(L"Введите имя!");
                SetFocus(hRegName);
                return 0;
            }

            if (wcslen(pass) == 0) {
                ShowMessage(L"Введите пароль!");
                SetFocus(hRegPass);
                return 0;
            }

            if (wcslen(pass2) == 0) {
                ShowMessage(L"Подтвердите пароль!");
                SetFocus(hRegPassConfirm);
                return 0;
            }

            if (wcscmp(pass, pass2) != 0) {
                ShowMessage(L"Пароли не совпадают!");
                SetFocus(hRegPass);
                return 0;
            }

            // Получаем город и возраст
            wchar_t city[50];
            GetWindowText(hCity, city, 50);

            wchar_t ageText[10];
            GetWindowText(hAge, ageText, 10);
            int age = _wtoi(ageText);

            // Создаем нового пользователя
            User newUser;
            wcscpy(newUser.name, name);
            wcscpy(newUser.password, pass);
            wcscpy(newUser.city, city);
            newUser.age = age;
            newUser.games = (SendMessage(hGames, BM_GETCHECK, 0, 0) == BST_CHECKED);
            newUser.books = (SendMessage(hBooks, BM_GETCHECK, 0, 0) == BST_CHECKED);
            newUser.music = (SendMessage(hMusic, BM_GETCHECK, 0, 0) == BST_CHECKED);
            newUser.sport = (SendMessage(hSport, BM_GETCHECK, 0, 0) == BST_CHECKED);

            users.push_back(newUser);
            currentUser = &users.back();

            // Добавляем пользователя в анкеты
            Profile newProfile;
            wcscpy(newProfile.name, name);
            wcscpy(newProfile.city, city);
            newProfile.age = age;
            newProfile.games = newUser.games;
            newProfile.books = newUser.books;
            newProfile.music = newUser.music;
            newProfile.sport = newUser.sport;
            profiles.push_back(newProfile);

            ShowMessage(L"Регистрация успешна!");
            ShowProfilesPage();
        }
        // Кнопка "Предыдущая"
        else if (id == 6) {
            if (currentProfileIndex > 0) {
                currentProfileIndex--;
                UpdateProfileDisplay();
            }
        }
        // Кнопка "Следующая"
        else if (id == 7) {
            if (currentProfileIndex < profiles.size() - 1) {
                currentProfileIndex++;
                UpdateProfileDisplay();
            }
        }
        break;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hWnd, msg, wParam, lParam);
}