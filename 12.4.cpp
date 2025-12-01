#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
using namespace std;

// ==================== Структура ====================
struct Student {
    char surname[50];
    char initials[10];
    int grades[5];
};

// ==================== Функції ====================

// Додавання студента
void addStudent(const char* filename) {
    Student s;
    cout << "Прізвище: ";
    cin.ignore();
    cin.getline(s.surname, 50);
    cout << "Ініціали: ";
    cin.getline(s.initials, 10);
    for (int i = 0; i < 5; i++) {
        cout << "Оцінка з предмету " << i + 1 << ": ";
        while (!(cin >> s.grades[i]) || s.grades[i] < 1 || s.grades[i] > 5) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Помилка. Введіть оцінку від 1 до 5: ";
        }
    }

    ofstream fout(filename, ios::binary | ios::app);
    fout.write((char*)&s, sizeof(Student));
    fout.close();
}

// Вивід всіх студентів
void printAllStudents(const char* filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) { cout << "Файл не знайдено.\n"; return; }

    Student s;
    cout << "\nСписок студентів:\n";
    while (fin.read((char*)&s, sizeof(Student))) {
        cout << "Прізвище: " << s.surname << ", Ініціали: " << s.initials << ", Оцінки: ";
        for (int i = 0; i < 5; i++) cout << s.grades[i] << " ";
        cout << endl;
    }
    fin.close();
}

// Допоміжні функції для відбору студентів
bool allFives(const Student& s) { for (int i = 0; i < 5; i++) if (s.grades[i] != 5) return false; return true; }
bool hasThree(const Student& s) { for (int i = 0; i < 5; i++) if (s.grades[i] == 3) return true; return false; }
bool hasOneOrTwoTwos(const Student& s) { int count = 0; for (int i = 0; i < 5; i++) if (s.grades[i] == 2) count++; return count == 1 || count == 2; }

// Вивід студентів з оцінками 5
void printOnlyFives(const char* filename) {
    ifstream fin(filename, ios::binary);
    Student s;
    cout << "\nСтуденти, що мають тільки 5:\n";
    while (fin.read((char*)&s, sizeof(Student)))
        if (allFives(s)) cout << s.surname << " " << s.initials << endl;
    fin.close();
}

// Вивід студентів з трійками
void printWithThrees(const char* filename) {
    ifstream fin(filename, ios::binary);
    Student s;
    cout << "\nСтуденти з трійками:\n";
    while (fin.read((char*)&s, sizeof(Student)))
        if (hasThree(s)) cout << s.surname << " " << s.initials << endl;
    fin.close();
}

// Вивід студентів з двійками (не більше однієї двійки виключено)
void printWithTwos(const char* filename) {
    ifstream fin(filename, ios::binary);
    Student s;
    cout << "\nСтуденти з двійками (не більше однієї двійки виключено):\n";
    while (fin.read((char*)&s, sizeof(Student)))
        if (hasOneOrTwoTwos(s)) cout << s.surname << " " << s.initials << endl;
    fin.close();
}

// Видалення студента
void deleteStudent(const char* filename, const string& surnameToDelete) {
    ifstream fin(filename, ios::binary);
    ofstream temp("temp.bin", ios::binary);
    Student s;
    while (fin.read((char*)&s, sizeof(Student)))
        if (surnameToDelete != s.surname) temp.write((char*)&s, sizeof(Student));
    fin.close(); temp.close();
    remove(filename); rename("temp.bin", filename);
}

// Редагування студента
void editStudent(const char* filename, const string& surnameToEdit) {
    fstream file(filename, ios::binary | ios::in | ios::out);
    Student s;
    while (file.read((char*)&s, sizeof(Student))) {
        if (surnameToEdit == s.surname) {
            cout << "Редагування студента " << s.surname << " " << s.initials << endl;
            cout << "Введіть нове прізвище: "; cin.ignore(); cin.getline(s.surname, 50);
            cout << "Введіть нові ініціали: "; cin.getline(s.initials, 10);
            for (int i = 0; i < 5; i++) {
                cout << "Оцінка з предмету " << i + 1 << ": ";
                while (!(cin >> s.grades[i]) || s.grades[i] < 1 || s.grades[i]>5) {
                    cin.clear(); cin.ignore(1000, '\n');
                    cout << "Помилка. Введіть оцінку від 1 до 5: ";
                }
            }
            file.seekp(-static_cast<long>(sizeof(Student)), ios::cur);
            file.write((char*)&s, sizeof(Student));
            break;
        }
    }
    file.close();
}

// ==================== Меню ====================
void menu() {
    char filename[50];
    cout << "Введіть ім'я файлу: "; cin >> filename;
    int choice;

    do {
        cout << "\nМеню:\n";
        cout << "1. Додати студента\n";
        cout << "2. Вивести всіх студентів\n";
        cout << "3. Вивести студентів з тільки 5\n";
        cout << "4. Вивести студентів з трійками\n";
        cout << "5. Вивести студентів з двійками\n";
        cout << "6. Видалити студента\n";
        cout << "7. Редагувати студента\n";
        cout << "0. Вихід\nВаш вибір: "; cin >> choice;

        switch (choice) {
        case 1: addStudent(filename); break;
        case 2: printAllStudents(filename); break;
        case 3: printOnlyFives(filename); break;
        case 4: printWithThrees(filename); break;
        case 5: printWithTwos(filename); break;
        case 6: { string s; cout << "Прізвище для видалення: "; cin >> s; deleteStudent(filename, s); break; }
        case 7: { string s; cout << "Прізвище для редагування: "; cin >> s; editStudent(filename, s); break; }
        }

    } while (choice != 0);
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    menu();
    return 0;
}

