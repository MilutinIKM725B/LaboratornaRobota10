#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Опис структури
struct Student {
    string surname;
    int number;
    int month;
    bool stipend;
};

// Виведення студента
void print_student(const Student& st) {
    cout << "Прізвище: " << st.surname
        << ", №: " << st.number
        << ", Місяць народження: " << st.month
        << ", Стипендія: " << (st.stipend ? "Так" : "Ні")
        << endl;
}

int main() {
    int n;
    cout << "Введіть кількість студентів: ";

    // Перевірка вводу
    if (!(cin >> n) || n <= 0) {
        cout << "Помилка вводу!" << endl;
        return 1;
    }

    cin.ignore(); // очищення буфера

    vector<Student> group(n);

    // Введення
    for (int i = 0; i < n; i++) {
        cout << "\nСтудент " << i + 1 << endl;

        cout << "Прізвище: ";
        getline(cin, group[i].surname);

        cout << "Порядковий номер: ";
        while (!(cin >> group[i].number)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Помилка! Введіть число: ";
        }

        do {
            cout << "Місяць народження (1-12): ";
            cin >> group[i].month;
        } while (group[i].month < 1 || group[i].month > 12);

        int temp;
        do {
            cout << "Отримує стипендію (1-так, 0-ні): ";
            cin >> temp;
        } while (temp != 0 && temp != 1);

        group[i].stipend = temp;

        cin.ignore(); // перед getline
    }

    // Виведення
    cout << "\n=== Повний список студентів ===\n";
    for (const auto& st : group) {
        print_student(st);
    }

    // Підрахунок
    int months[12] = { 0 };

    for (const auto& st : group) {
        months[st.month - 1]++;
    }

    int maxIndex = 0;
    for (int i = 1; i < 12; i++) {
        if (months[i] > months[maxIndex]) {
            maxIndex = i;
        }
    }

    cout << "\nНайбільше студентів народилось у місяці № "
        << maxIndex + 1
        << " (кількість: " << months[maxIndex] << ")" << endl;

    return 0;
}