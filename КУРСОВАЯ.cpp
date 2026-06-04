#include<iostream>
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

using namespace std;

// Константы роли пользователей
const int ROLE_USER = 1;
const int ROLE_ADMIN = 2;

// Константы значений
const int MAX_ATTEMPTS = 3;
const int MAX_DRIVERS = 100;
const int MAX_USERS = 100;
const int STRING_SIZE = 100;
const int MAX_LOGIN = 20;
const int MAX_PASSWORD = 20;
const int MAX_WORKING_HOURS = 190;

// Константы файлов
const char* USERS_FILE = "users.bin";
const char* DRIVERS_FILE = "drivers.bin";

// Структура учетных записей 
struct User {
    char login[MAX_LOGIN];
    char password[MAX_PASSWORD];
    int role;
};

// Структура водителей
struct Driver {
    char fullName[STRING_SIZE];
    int personnelNumber;
    float workingHours;
    char carNumber[STRING_SIZE];
    char licenseCategory[STRING_SIZE];
};

// Структура данных программы
struct AppState {
    User users[MAX_USERS];
    int userCount;
    Driver drivers[MAX_DRIVERS];
    int driverCount;
    int currentUserId;
    int currentUserRole;
};

struct AppState state;

// Прототипы функций
void clearInput(void);   // Очистка буффера ввода
int loadUsers(void);   // Загрузка пользователей из файла
int saveUsers(void);   // Сохранение пользователей в файл
int loadDrivers(void);   // Загрузка водителей из файла
int saveDrivers(void);   // Сохранение водителей в файл
void createDefaultAdmin(void);   // Создание учётной записи администратора по умолчанию
int isLoginUnique(const char *login);   // Проверка уникальности логина
int isValidCredentials(const char *login, const char *password);   // Проверка логина и пароля
int isValidPersonnelNumber(int personnelNumber);   // Проверка корректности табельного номера
int isPersonnelNumberUnique(int personnelNumber);   // Проверка уникальности табельного номера
int showLoginScreen(void);   // Вывод экрана авторизации
void showAdminMenu(void);   // Вывод меню администратора
void showDriversManagementMenu(void);   // Вывод меню управления водителями
void addDriver(void);   // Добавление водителей
void editDriver(void);   // Редактирование водителей
void deleteDriver(void);   // Удаление водителей
void displayDrivers(void);   // Вывод водителей
void sortDriversByHours(void);   // Сортировка водителей по рабочему времени за месяц
void searchDriversMenu(void);   // Вывод меню поиска водителей
void searchDriversByPersonnelNumber(void);   // Поиск водителей по табельному номеру
void searchDriversBySameName(void);   // Поиск водителей по одинаковым ФИО
void showUsersManagementMenu(void);   // Вывод меню управления пользователями
void addUser(void);   // Добавление учетной записи пользователя
void showEditUserMenu(void);   // Меню редактирования пользователей
void editOwnUser(void);   // Редактирование собствнной учетной записи
void editOtherUser(void);   // Редактирование пользовательских учетных записей
void showUserMenu(void);   // Вывод меню пользователя
void deleteUser(void);   // Удаление пользователей
void displayUsers(void);   // Вывод пользователей

// Очистка буфера ввода
void clearInput(void) {
    while (getchar() != '\n');
}

// Загрузка пользователей из файла
int loadUsers(void) {
    FILE *file;
    if (!(file = fopen(USERS_FILE, "rb"))) {
        return 0;
    }
    if (fread(&state.userCount, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }
    if (state.userCount > MAX_USERS) {
        fclose(file);
        return 0;
    }
    if (fread(state.users, sizeof(User), state.userCount, file) != state.userCount) {
        fclose(file);
        return 0;
    }
    fclose(file);
    return 1;
}

// Сохранение пользователей в файл
int saveUsers(void) {
    FILE *file;
    if (!(file = fopen(USERS_FILE, "wb"))) {
        return 0;
    }
    if (fwrite(&state.userCount, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }
    if (fwrite(state.users, sizeof(User), state.userCount, file) != state.userCount) {
        fclose(file);
        return 0;
    }
    fclose(file);
    return 1;
}

// Загрузка водителей из файла
int loadDrivers(void) {
    FILE *file;
    if (!(file = fopen(DRIVERS_FILE, "rb"))) {
        return 0;
    }
    if (fread(&state.driverCount, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }
    if (state.driverCount > MAX_DRIVERS) {
        fclose(file);
        return 0;
    }
    if (fread(state.drivers, sizeof(Driver), state.driverCount, file) != state.driverCount) {
        fclose(file);
        return 0;
    }
    fclose(file);
    return 1;
}

// Сохранение водителей в файл
int saveDrivers(void) {
    FILE *file;
    if (!(file = fopen(DRIVERS_FILE, "wb"))) {
        return 0;
    }
    if (fwrite(&state.driverCount, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }
    if (fwrite(state.drivers, sizeof(Driver), state.driverCount, file) != state.driverCount) {
        fclose(file);
        return 0;
    }
    fclose(file);
    return 1;
}

// Создание учетной записи администратора по умолчанию
void createDefaultAdmin(void) {
    state.userCount = 1;
    strcpy(state.users[0].login, "admin");
    strcpy(state.users[0].password, "admin");
    state.users[0].role = ROLE_ADMIN;
    if (!saveUsers()) {
        cout << "Ошибка: не удалось создать учетную запись администратора по умолчанию." << endl;
        return;
    }
    cout << "Создана учетная запись администратора по умолчанию." << endl << endl;
    cout << "Логин: "<< state.users[0].login << endl;
    cout << "Пароль: "<< state.users[0].password << endl << endl;
    system("pause");
}

// Проверка уникальности логина
int isLoginUnique(const char *login) {
    int i;
    for (i = 0; i < state.userCount; i++) {
        if (strcmp(state.users[i].login, login) == 0) {
            return 0;
        }
    }
    return 1;
}

// Проверка логина и пароля
int isValidCredentials(const char *login, const char *password) {
    int i;
    for (i = 0; i < state.userCount; i++) {
        if (strcmp(state.users[i].login, login) == 0 && strcmp(state.users[i].password, password) == 0) {
            state.currentUserId = i;
            state.currentUserRole = state.users[i].role;
            return 1;
        }
    }
    return 0;
}

// Проверка корректности табельного номера
int isValidPersonnelNumber(int personnelNumber) {
    if (personnelNumber > 0 && personnelNumber <= MAX_DRIVERS) {
        return 1;
    }
    return 0;
}

// Проверка уникальности табельного номера
int isPersonnelNumberUnique(int personnelNumber) {
    int i;
    for (i = 0; i < state.driverCount; i++) {
        if (state.drivers[i].personnelNumber == personnelNumber) {
            return 0;
        }
    }
    return 1;
}


// Вывод экрана авторизации
int showLoginScreen(void) {
    int attempts = 0;
    char choice, login[MAX_LOGIN], password[MAX_PASSWORD];
    while (attempts < MAX_ATTEMPTS) {
        system("cls");
        cout << "===== СТРУКТУРА БАЗЫ ДАННЫХ ВОДИТЕЛЕЙ =====" << endl << endl;
        cout << "Авторизация:" << endl << endl;
        cout << "Введите символ для начала авторизации (0 - завершение программы): ";
        cin >> choice;
        if (choice == '0') {
            state.currentUserId = -1;
            return 0; 
        }
        clearInput();
        cout << endl << "Введите логин: ";
        cin.width(MAX_LOGIN); 
        cin >> login;
        clearInput();
        cout << "Введите пароль: ";
        cin.width(MAX_PASSWORD); 
        cin >> password;
        clearInput();
        cout << endl;
        if (isValidCredentials(login, password)) {
        	cout << "Авторизация успешно выполнена." << endl << endl;
        	system("pause");
			return 1; 
        }
        attempts++;
        cout << "Ошибка: неверный логин или пароль." << endl << endl;
        if (attempts >= MAX_ATTEMPTS) {
            cout << "Превышено максимальное количество попыток." << endl;
            clearInput();
            state.currentUserId = -1;
            return 0;
        }
        cout << "Осталось попыток авторизации: " << (MAX_ATTEMPTS - attempts) << endl << endl;
        system("pause");
    }
    return 0;
}

// Вывод меню администратора
void showAdminMenu(void) {
    int choice;
    do {
        system("cls");
        cout << "===== МЕНЮ АДМИНИСТРАТОРА =====" << endl << endl;
        cout << "1. Управление водителями" << endl;
        cout << "2. Управление пользователями" << endl;
        cout << "0. Выход из учетной записи" << endl << endl;
        cout << "Ваш выбор: ";
        if (!(cin >> choice)) {
            cin.clear();
            clearInput();
            choice = -1;
        }
        switch (choice) {
            case 1: showDriversManagementMenu(); break;
            case 2: showUsersManagementMenu(); break;
            case 0: state.currentUserId = -1; break;
            default: cout << endl << "Ошибка: некорректный ввод." << endl << endl; system("pause"); break;
        }
    } while (choice != 0);
}

// Вывод меню управления водителями
void showDriversManagementMenu(void) {
    int choice;
    do {
        system("cls");
        cout << "===== МЕНЮ УПРАВЛЕНИЯ ВОДИТЕЛЯМИ =====" << endl << endl;
        cout << "1. Добавление водителей" << endl;
        cout << "2. Редактирование водителей" << endl;
        cout << "3. Удаление водителей" << endl;
        cout << "4. Список водителей" << endl;
        cout << "5. Сортировка водителей" << endl;
        cout << "6. Поиск водителей" << endl;
        cout << "0. Возврат в меню" << endl << endl;
        cout << "Ваш выбор: ";
        if (!(cin >> choice)) {
            cin.clear();
            clearInput();
            choice = -1;
        }
        switch (choice) {
            case 1: addDriver(); break;
            case 2: editDriver(); break;
            case 3: deleteDriver(); break;
            case 4: displayDrivers(); break;
            case 5: sortDriversByHours(); break;
            case 6: searchDriversMenu(); break;
            case 0: break;
            default: cout << endl << "Некорректный ввод." << endl << endl; system("pause"); break;
        }
    } while (choice != 0);
}

// Добавление водителей
void addDriver(void) {
	int i, hasChar;
    Driver newDriver;
    system("cls");
	cout << "===== МЕНЮ ДОБАВЛЕНИЯ ВОДИТЕЛЕЙ =====" << endl << endl;
	cout << "Количество водителей: " << state.driverCount << endl;
	cout << "Возможно добавить водителей: " << MAX_DRIVERS - state.driverCount << endl;
    if (state.driverCount >= MAX_DRIVERS) {
        cout << endl << "Достигнуто максимальное количество водителей." << endl << endl;
        system("pause");
        return;
    }
    clearInput();
    cout << endl;
    do {
    	hasChar = 0;
        cout << "Введите ФИО: ";
        cin.getline(newDriver.fullName, STRING_SIZE);
        if (cin.fail()) {
        	cin.clear();
        	clearInput();
        	break;
		}
        for (i = 0; newDriver.fullName[i]; i++) {
        	if (!isspace(newDriver.fullName[i])) {
        		hasChar = 1;
			}
		}
        if (!hasChar) {
            cout << "Ошибка: некорректный ввод." << endl;
            continue;
        }
        break;
    } while (true);
    do {
        cout << "Введите табельный номер (максимальный: " << MAX_DRIVERS << "): ";
        if (!(cin >> newDriver.personnelNumber)) {
            cout << "Ошибка: некорректный ввод." << endl;
            cin.clear();
            clearInput();
            continue;
        }
        if (!isValidPersonnelNumber(newDriver.personnelNumber)) {
            cout << "Ошибка: некорректный ввод." << endl;
        } else if (!isPersonnelNumberUnique(newDriver.personnelNumber)) {
            cout << "Ошибка: табельный номер уже существует." << endl;
        } else {
            break;
        }
    } while (true);
    do {
        cout << "Введите рабочее время за месяц (в часах, максимум " << MAX_WORKING_HOURS << "): ";
        if (!(cin >> newDriver.workingHours)) {
            cout << "Ошибка: некорректный ввод." << endl;
            cin.clear();
            clearInput();
            continue;
        }
        if (newDriver.workingHours < 0 || newDriver.workingHours > MAX_WORKING_HOURS) {
            cout << "Ошибка: некорректный ввод." << endl;
        } else {
            break;
        }
    } while (true);
    do {
    	cout << "Введите номер транспорта: ";
        clearInput();
        cin.getline(newDriver.carNumber, STRING_SIZE);
        if (cin.fail()) {
    	    cin.clear();
    	    clearInput();
           break;
	    }
	    break;
	} while(true);
    do {
        cout << "Введите категорию удостоверения (A, B, C, D, E): ";
        cin >> newDriver.licenseCategory;
        if (strlen(newDriver.licenseCategory) != 1) {
            cout << "Ошибка: некорректный ввод." << endl;
            clearInput();
            continue;
        }
        char lic = newDriver.licenseCategory[0];
        lic = toupper(lic);
        if (lic == 'A' || lic == 'B' || lic == 'C' || lic == 'D' || lic == 'E') {
            newDriver.licenseCategory[0] = lic;
            break;
        } else {
            cout << "Ошибка: некорректный ввод." << endl;
        }
    } while(true);
    state.drivers[state.driverCount++] = newDriver;
    saveDrivers();
    cout << endl << "Водитель успешно добавлен." << endl << endl;
    system("pause");
}

// Редактирование водителей
void editDriver(void) {
    int i, j, choice, newPersonnelNumber, hasChar;
    system("cls");
    cout << "===== МЕНЮ РЕДАКТИРОВАНИЯ ВОДИТЕЛЕЙ =====" << endl << endl;
    if (state.driverCount == 0) {
        cout << "Список пуст." << endl << endl;
        system("pause");
        return;
    }
    cout << "Список водителей:" << endl << endl;
    for (i = 0; i < state.driverCount; i++) {
        cout << i + 1 << ". " << state.drivers[i].fullName << " (табельный номер: " << state.drivers[i].personnelNumber << ")" << endl;
    }
    cout << endl;
    do {
        cout << "Выберите водителя (0 - возврат в меню): ";
        if (!(cin >> choice)) {
            cout << "Ошибка: некорректный ввод." << endl;
            cin.clear();
            clearInput();
            continue;
        }
        if (choice < 1 || choice > state.driverCount) {
        	if (choice != 0) {
        		cout << "Ошибка: некорректный ввод." << endl;
                continue;
			}
			return;
        }
        break;
    } while (true);
    i = choice - 1;
    clearInput();
    cout << endl;
    do {
        hasChar = 0;
        cout << "Введите новые ФИО: ";
        cin.getline(state.drivers[i].fullName, STRING_SIZE);
        if(cin.fail()) {
        	cin.clear();
        	clearInput();
        	break;
		}
        for (j = 0; state.drivers[i].fullName[j]; j++) {
            if (!isspace(state.drivers[i].fullName[j])) {
                hasChar = 1;
                break;
            }
        }
        if (!hasChar) {
            cout << "Ошибка: некорректный ввод." << endl;
            continue;
        }
        break;
    } while (true);
    do {
        cout << "Введите новый табельный номер (максимальный: " << MAX_DRIVERS << "): ";
        if (!(cin >> newPersonnelNumber)) {
            cout << "Ошибка: некорректный ввод." << endl;
            cin.clear();
            clearInput();
            continue;
        }
        if (!isValidPersonnelNumber(newPersonnelNumber)) {
            cout << "Ошибка: некорректный ввод." << endl; 
        } else if (newPersonnelNumber != state.drivers[i].personnelNumber && 
                   !isPersonnelNumberUnique(newPersonnelNumber)) {
            cout << "Ошибка: табельный номер уже существует." << endl;
        } else {
            state.drivers[i].personnelNumber = newPersonnelNumber;
            break;
        }
    } while (true);
    do {
        cout << "Введите новое рабочее время (в часах, максимум " << MAX_WORKING_HOURS << "): ";
        if (!(cin >> state.drivers[i].workingHours)) {
            cout << "Ошибка: некорректный ввод." << endl;
            cin.clear();
            clearInput();
            continue;
        }
        if (state.drivers[i].workingHours < 0 || state.drivers[i].workingHours > MAX_WORKING_HOURS) {
            cout << "Ошибка: некорректный ввод." << endl;
        } else {
            break;
        }
    } while (true);
    do {
    	cout << "Введите новый номер транспорта: ";
        clearInput();
        cin.getline(state.drivers[i].carNumber, STRING_SIZE);
        if (cin.fail()) {
    	    cin.clear();
    	    clearInput();
           break;
	    }
	    break;
	} while(true);
    do {
        cout << "Новая категория удостоверения (A, B, C, D, E): ";
        cin >> state.drivers[i].licenseCategory;
        if (strlen(state.drivers[i].licenseCategory) != 1) {
            cout << "Ошибка: некорректный ввод." << endl;
            clearInput();
            continue;
        }
        char lic = toupper(state.drivers[i].licenseCategory[0]);
        if (lic == 'A' || lic == 'B' || lic == 'C' || lic == 'D' || lic == 'E') {
            state.drivers[i].licenseCategory[0] = lic;
            break;
        } else {
            cout << "Ошибка: некорректный ввод." << endl;
        }
    } while (true);
    saveDrivers();
    cout << endl << "Водитель успешно отредактирован." << endl << endl;
    system("pause");
}

// Удаление водителей
void deleteDriver(void) {
    int i, choice;
    char confirm;
    system("cls");
	cout << "===== МЕНЮ УДАЛЕНИЯ ВОДИТЕЛЕЙ =====" << endl << endl;
    if (state.driverCount == 0) {
        cout << "Список пуст." << endl << endl;
        system("pause");
        return;
    }
    cout << "Список водителей:" << endl << endl;
    for (i = 0; i < state.driverCount; i++) {
        cout << i + 1 << ". " << state.drivers[i].fullName << " (табельный номер: " << state.drivers[i].personnelNumber << ")" << endl;
    }
    cout << endl;
    do {
    	cout << "Выберите водителя (0 - возврат в меню): ";
        if (!(cin >> choice)) {
            cout << "Ошибка: некорректный ввод." << endl;
            cin.clear();
            clearInput();
            continue;
        }
        if (choice < 1 || choice > state.driverCount) {
            if (choice != 0) {
        	    cout << "Ошибка: некорректный ввод." << endl;
        	    continue;
		    }
            return;
        }
        break;
    } while (true);
    cout << endl << "Вы действительно желаете удалить водителя? (Y - подтверждение): ";
    cin >> confirm;
    confirm = toupper(confirm);
    if (confirm == 'Y') {
        for (i = choice - 1; i < state.driverCount - 1; i++) {
            state.drivers[i] = state.drivers[i + 1];
        }
        state.driverCount--;
        saveDrivers();
        cout << endl << "Удаление водителя успешно выполнено." << endl << endl;
    } else {
        cout << endl << "Удаление водителя отменено." << endl << endl;
    }
    system("pause");
}

// Вывод водителей
void displayDrivers(void) {
	int i;
	system("cls");
	cout << "===== МЕНЮ СПИСКА ВОДИТЕЛЕЙ =====" << endl << endl;
    if (state.driverCount == 0) {
        cout << "Список пуст." << endl << endl;
        system("pause");
        return;
    }
    cout << "Список водителей:" << endl << endl;
    for (i = 0; i < state.driverCount; i++) {
        cout << i + 1 << ". ФИО: " << state.drivers[i].fullName << endl;
        cout << "   Табельный номер: " << state.drivers[i].personnelNumber << endl;
        cout << "   Рабочее время (часов, за месяц): " << state.drivers[i].workingHours << endl;
        cout << "   Номер транспорта: " << state.drivers[i].carNumber << endl;
        cout << "   Категория удостоверения: " << state.drivers[i].licenseCategory << endl;
        cout << "---------------------------------------------" << endl;
    }
    cout << endl;
    system("pause");
}

// Сортировка водителей по рабочему времени за месяц
void sortDriversByHours(void) {
	int i, j;
    Driver temp;
    system("cls");
	cout << "===== МЕНЮ СОРТИРОВКИ ВОДИТЕЛЕЙ =====" << endl << endl;
	if (state.driverCount == 0) {
        cout << "Список пуст." << endl << endl;
        system("pause");
        return;
    }
    for (i = 0; i < state.driverCount - 1; i++) {
        for (j = 0; j < state.driverCount - i - 1; j++) {
            if (state.drivers[j].workingHours > state.drivers[j + 1].workingHours) {
                temp = state.drivers[j];
                state.drivers[j] = state.drivers[j + 1];
                state.drivers[j + 1] = temp;
            }
        }
    }
    saveDrivers();
    cout << "Водители отсортированы в порядке возрастания рабочих часов." << endl << endl;
    system("pause");
}

// Вывод меню поиска водителей
void searchDriversMenu(void) {
    int choice;
    do {
    	system("cls");
        cout << "===== МЕНЮ ПОИСКА ВОДИТЕЛЕЙ =====" << endl << endl;
        if (state.driverCount == 0) {
            cout << "Список пуст." << endl << endl;
            system("pause");
            return;
        }
        cout << "1. Поиск по табельному номеру" << endl;
        cout << "2. Поиск водителей с одинаковыми ФИО" << endl << endl;
		do {
    	    cout << "Выберите критерий поиска (0 - возврат в меню): ";
            if (!(cin >> choice)) {
                cout << "Ошибка: некорректный ввод." << endl;
                cin.clear();
                clearInput();
                continue;
            }
            if (choice < 1 || choice > 2) {
        	    if (choice != 0) {
                    cout << "Ошибка: некорректный ввод." << endl;
                    continue;
                }
                return;
            }
            break;
        } while (true);
        switch (choice) {
            case 1: searchDriversByPersonnelNumber(); break;
            case 2: searchDriversBySameName(); break;
            case 0: break;
            default: cout << "Ошибка: некорректный ввод." << endl; break;
        }
    } while (choice != 0);
}

// Поиск водителей по табельному номеру
void searchDriversByPersonnelNumber(void) {
    int i, personnelNumber, found;
        system("cls");
        cout << "===== МЕНЮ ПОИСКА ВОДИТЕЛЕЙ ПО ТАБЕЛЬНОМУ НОМЕРУ =====" << endl << endl;
        do {
        	cout << "Введите табельный номер (0 - возврат в меню): ";
            if (!(cin >> personnelNumber) || personnelNumber < 0) {
                cout << "Ошибка: некорректный ввод." << endl;
                cin.clear();
                clearInput();
                continue;
            }
            if (personnelNumber == 0) {
                return;
            }
            break;
		} while (true);
        found = 0;
        for (i = 0; i < state.driverCount; i++) {
            if (state.drivers[i].personnelNumber == personnelNumber) {
                cout << endl << "ФИО: " << state.drivers[i].fullName << endl;
                cout << "Табельный номер: " << state.drivers[i].personnelNumber << endl;
                cout << "Рабочее время (часов, за месяц): " << state.drivers[i].workingHours << endl;
                cout << "Номер транспорта: " << state.drivers[i].carNumber << endl;
                cout << "Категория удостоверения: " << state.drivers[i].licenseCategory << endl;
                found = 1;
                break;
            }
        }
        if (found == 0) {
            cout << endl << "Водитель не найден." << endl;
        }
    cout << endl;
    system("pause");
}

// Поиск водителей c одинаковыми ФИО
void searchDriversBySameName(void) {
    int i, j, temp, found = 0, index[MAX_DRIVERS];
    system("cls");
    cout << "===== ПОИСК ВОДИТЕЛЕЙ С ОДИНАКОВЫМИ ФИО =====" << endl << endl;
    if (state.driverCount == 0) {
        cout << "Список пуст." << endl << endl;
        system("pause");
        return;
    }
    for (i = 0; i < state.driverCount; i++) {
        index[i] = i;
    }
    for (i = 0; i < state.driverCount - 1; i++) {
        for (j = 0; j < state.driverCount - i - 1; j++) {
            if (strcmp(state.drivers[index[j]].fullName, 
                       state.drivers[index[j + 1]].fullName) > 0) {
                temp = index[j];
                index[j] = index[j + 1];
                index[j + 1] = temp;
            }
        }
    }
    i = 0;
    while (i < state.driverCount) {
        j = i + 1;
        while (j < state.driverCount && 
               strcmp(state.drivers[index[i]].fullName, 
                      state.drivers[index[j]].fullName) == 0) {
            j++;
        }
        if (j - i > 1) {
        	cout << "Список водителей:" << endl << endl;
            cout << "ФИО: " << state.drivers[index[i]].fullName << endl;
            for (int k = i; k < j; k++) {
                cout << (k - i + 1) << ". Табельный номер: " 
                     << state.drivers[index[k]].personnelNumber << endl;
            }
            cout << "---------------------------------------------" << endl;
            found = 1;
        }
        i = j;
    }
    if (!found) {
        cout << "Водители с одинаковыми ФИО не найдены." << endl;
    }
    cout << endl;
    system("pause");
}

// Вывод меню управления пользователями
void showUsersManagementMenu(void) {
    int choice;
    do {
        system("cls");
        cout << "===== МЕНЮ УПРАВЛЕНИЯ ПОЛЬЗОВАТЕЛЯМИ =====" << endl << endl;
        cout << "1. Добавление пользователей" << endl;
        cout << "2. Редактирование пользователей" << endl;
        cout << "3. Удаление пользователей" << endl;
        cout << "4. Список пользователей" << endl;
        cout << "0. Возврат в меню" << endl << endl;
        cout << "Ваш выбор: ";
        if (!(cin >> choice)) {
            cin.clear();
            clearInput();
            choice = -1;
        }
        switch (choice) {
            case 1: addUser(); break;
            case 2: showEditUserMenu(); break;
            case 3: deleteUser(); break;
            case 4: displayUsers(); break;
            case 0: break;
            default: cout << endl << "Ошибка: некорректный ввод." << endl << endl; system("pause"); break;
        }
    } while (choice != 0);
}

// Добавление учетной записи пользователя
void addUser(void) {
    system("cls");
    cout << "===== МЕНЮ ДОБАВЛЕНИЯ ПОЛЬЗОВАТЕЛЕЙ =====" << endl << endl;
    if (state.userCount >= MAX_USERS) {
        cout << "Достигнуто максимальное количество пользователей." << endl;
        system("pause");
        return;
    }
    User newUser;
    do {
        cout << "Введите логин: ";
        cin.width(MAX_LOGIN); 
        cin >> newUser.login;
        clearInput();
        if (!isLoginUnique(newUser.login)) {
            cout << "Ошибка: данный логин уже существует." << endl;
            continue;
        }
        break;
    } while (true);
    cout << "Введите пароль: ";
    cin.width(MAX_LOGIN); 
    cin >> newUser.password;
    clearInput();
    do {
        cout << "Введите роль (1 - пользователь, 2 - администратор): ";
        if (!(cin >> newUser.role)) {
        	cout << "Ошибка: некорректный ввод." << endl;
            cin.clear();
            clearInput();
            continue;
		}
        if (newUser.role != ROLE_ADMIN && newUser.role != ROLE_USER) {
            cout << "Ошибка: некорректный ввод." << endl;
            continue;
        }
        break;
    } while (true);
    state.users[state.userCount++] = newUser;
    saveUsers();
    cout << endl << "Учетная запись успешно добавлена." << endl << endl;
    system("pause");
}

// Вывод меню редактирования пользователей
void showEditUserMenu(void) {
    int choice;
    do {
    	system("cls");
        cout << "===== МЕНЮ РЕДАКТИРОВАНИЯ ПОЛЬЗОВАТЕЛЕЙ =====" << endl << endl;
        if (state.userCount == 0) {
            cout << "Список пуст." << endl << endl;
            system("pause");
            return;
        }
        cout << "1. Редактирование собственной учетной записи" << endl;
        cout << "2. Редактирование пользовательских учетных записей" << endl << endl;
        do {
            cout << "Выберите критерий редактирования (0 - возврат в меню): ";
            if (!(cin >> choice)) {
                cout << "Ошибка: некорректный ввод." << endl;
                cin.clear();
                clearInput();
                continue;
            }
            if (choice < 1 || choice > 2) {
        	    if (choice != 0) {
                    cout << "Ошибка: некорректный ввод." << endl;
                    continue;
                }
                return;
            }
            break;
        } while (true);
        switch (choice) {
            case 1: editOwnUser(); break;
            case 2: editOtherUser(); break;
            case 0: return;
        }
    } while (true);
}

// Редактирование собствнной учетной записи
void editOwnUser(void) {
    int i;
    char newLogin[MAX_LOGIN];
    system("cls");
    cout << "===== РЕДАКТИРОВАНИЕ СОБСТВЕННОЙ УЧЕТНОЙ ЗАПИСИ =====" << endl << endl;
    i = state.currentUserId;
    do {
        cout << "Введите новый логин: ";
        cin.width(MAX_LOGIN); 
        cin >> newLogin;
        clearInput();
        if (strcmp(newLogin, state.users[i].login) == 0) {
            break;	
		} else if (!isLoginUnique(newLogin)) {
            cout << "Ошибка: данный логин уже существует." << endl;
            continue;
        }
        break;
    } while (true);
    strcpy(state.users[i].login, newLogin);
    cout << "Введите новый пароль: ";
    cin.width(MAX_PASSWORD); 
    cin >> state.users[i].password;
    clearInput();
    saveUsers();
    cout << endl << "Учетная запись успешно отредактированна." << endl << endl;
    system("pause");
}

// Редактирование пользовательских учетных записей
void editOtherUser(void) {
    int i, choice, userPositions[MAX_USERS], userCount = 0;
    char newLogin[MAX_LOGIN];
    system("cls");
    cout << "===== РЕДАКТИРОВАНИЕ ПОЛЬЗОВАТЕЛЬСКИХ УЧЕТНЫХ ЗАПИСЕЙ =====" << endl << endl;
    for (i = 0; i < state.userCount; i++) {
        if (state.users[i].role == ROLE_USER) {
            userPositions[userCount++] = i;
        }
    }
    if (userCount == 0) {
        cout << "Список пуст." << endl << endl;
        system("pause");
        return;
    }
    cout << "Список пользователей:" << endl << endl;
    for (i = 0; i < userCount; i++) {
        cout << i + 1 << ". " << state.users[userPositions[i]].login << " (Пользователь)" << endl;
    }
    cout << endl;
    do {
    	cout << "Выберите учетную запись (0 - возврат в меню): ";
        if (!(cin >> choice)) {
        	cout << "Ошибка: некорректный ввод." << endl;
            cin.clear();
            clearInput();
            continue;
        }
        if (choice < 1 || choice > userCount) {
            if (choice != 0) {
                cout << "Ошибка: некорректный ввод." << endl;
                continue;
            }
            return;
        }
        break;
	} while (true);
    i = userPositions[choice - 1];
    cout << endl;
    do {
        cout << "Введите новый логин: ";
        cin.width(MAX_LOGIN); 
        cin >> newLogin;
        clearInput();
        if (strcmp(newLogin, state.users[i].login) == 0) {
            break;
        }
        if (!isLoginUnique(newLogin)) {
            cout << "Ошибка: данный логин уже существует." << endl;
            continue;
        }
        break;
    } while (true);
    strcpy(state.users[i].login, newLogin);
    cout << "Введите новый пароль: ";
    cin.width(MAX_LOGIN); 
    cin >> state.users[i].password;
    clearInput();
    do {
        cout << "Введите новую роль (1 - пользователь, 2 - администратор): ";
        if (!(cin >> state.users[i].role)) {
            cout << "Ошибка: некорректный ввод." << endl;
            cin.clear();
            clearInput();
            continue;
        }
        if (state.users[i].role != ROLE_ADMIN && state.users[i].role != ROLE_USER) {
            cout << "Ошибка: некорректный ввод." << endl;
            continue;
        }
        break;
    } while (true);
    saveUsers();
    cout << endl << "Учетная запись успешно отредактирована." << endl << endl;
    system("pause");
}

// Вывод меню пользователя
void showUserMenu(void) {
    int choice;
    do {
        system("cls");
        cout << "===== МЕНЮ ПОЛЬЗОВАТЕЛЯ =====" << endl << endl;
        cout << "1. Список водителей" << endl;
        cout << "2. Поиск водителей" << endl;
        cout << "3. Сортировка водителей" << endl;
        cout << "0. Выход из учетной записи" << endl << endl;
		cout << "Ваш выбор: ";
        if (!(cin >> choice)) {
            cin.clear();
            clearInput();
            choice = -1;
        }
        switch (choice) {
            case 1: displayDrivers(); break;
            case 2: searchDriversMenu(); break;
            case 3: sortDriversByHours(); break;
            case 0: state.currentUserId = -1; break;
            default: cout << endl << "Ошибка: некорректный ввод." << endl << endl; system("pause"); break;
        }
    } while (choice != 0);
}

// Удаление пользователей
void deleteUser(void) {
    int i, choice;
    char confirm;
    system("cls");
    cout << "===== МЕНЮ УДАЛЕНИЯ ПОЛЬЗОВАТЕЛЕЙ =====" << endl << endl;
    if (state.userCount == 0) {
        cout << "Список пуст." << endl << endl;
        system("pause");
        return;
    }
    cout << "Список пользователей:" << endl << endl;
    for (i = 0; i < state.userCount; i++) {
        cout << i + 1 << ". " << state.users[i].login << " (";
        if (state.users[i].role == ROLE_ADMIN) {
            cout << "Администратор";
        } else {
            cout << "Пользователь";
        }
        cout << ")" << endl;
    }
    cout << endl;
    do {
        cout << "Выберите учетную запись (0 - возврат в меню): ";
        if (!(cin >> choice)) {
            cout << "Ошибка: некорректный ввод." << endl;
            cin.clear();
            clearInput();
            continue;
        }
        if (choice < 1 || choice > state.userCount) {
            if (choice != 0) {
        	    cout << "Ошибка: некорректный ввод." << endl;
        	    continue;
		    }
            return;
        }
        i = choice - 1;
        if (i == state.currentUserId) {
            cout << "Ошибка: невозможно удалить собственную учетную запись." << endl;
            continue;
        }
        if (state.users[i].role == ROLE_ADMIN) {
            cout << "Ошибка: невозможно удалить учетную запись администратора." << endl;
            continue;
        }
        break;
    } while (true);
    cout << endl << "Вы действительно желаете удалить учетную запись? (Y - подтверждение): ";
    cin >> confirm;
    confirm = toupper(confirm);
    if (confirm == 'Y') {
        for (i = choice - 1; i < state.userCount - 1; i++) {
            state.users[i] = state.users[i + 1];
        }
        state.userCount--;
        if (state.currentUserId > choice - 1) {
            state.currentUserId--;
        }
        saveUsers();
        cout << endl << "Учетная запись успешно удалена." << endl << endl;
    } else {
        cout << endl << "Удаление учетной записи отменено." << endl << endl;
    }
    system("pause");
}

// Вывод пользователей
void displayUsers(void) {
	int i;
    system("cls");
    cout << "===== МЕНЮ СПИСКА ПОЛЬЗОВАТЕЛЕЙ =====" << endl << endl;
    cout << "Список пользователей: " << endl << endl;
    for (i = 0; i < state.userCount; i++) {
    	cout << i + 1 << ". " << state.users[i].login << " (";
        if (state.users[i].role == ROLE_ADMIN) {
    		cout << "Администратор";
		} else {
    		cout << "Пользователь";
		}
	cout << ")" << endl;
    }
    cout << endl;
    system("pause");
}

// Главная функция
int main() {
    state.userCount = 0;
    state.driverCount = 0;
    state.currentUserId = -1;
    state.currentUserRole = -1;
    if (loadUsers() == 0) {
        createDefaultAdmin();
        loadUsers();
    }
    loadDrivers();
    while (showLoginScreen() == 1) {
        if (state.currentUserRole == ROLE_ADMIN) {
            showAdminMenu();
        } else {
            showUserMenu();
        }
        state.currentUserId = -1;
    }
    cout << endl << "Программа завершена.";
    return 0;
}