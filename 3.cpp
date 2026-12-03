#include <iostream>
#include <string>
using namespace std;

struct Subject {
    string name;
    int grade;
};
struct Student {
    string name, id;
    Subject subjects[3];
    int total;
};
int main() {
    Student students[1000];
    int n, best = 0;
    cout << "Student count: ";
    if (!(cin >> n) || n < 1 || n > 1000) {
        cout << "Invalid input\n";
        return 1;
    }
    for (int i = 0; i < n; i++) {
        cout << "Name: ";
        getline(cin >> ws, students[i].name);
        cout << "Student ID: ";
        getline(cin >> ws, students[i].id);
        students[i].total = 0;
        for (int j = 0; j < 3; j++) {
            cout << "Subject: ";
            getline(cin >> ws, students[i].subjects[j].name);
            cout << "Grade: ";
            int grade;
            if (!(cin >> grade) || grade < 0 || grade > 100) {
                cout << "Invalid input\n";
                return 1;
            }
            students[i].subjects[j].grade = grade;
            students[i].total += grade;
        }
        if (students[i].total > best)
            best = students[i].total;
    }
    cout << "\nSession results:\n";
    for (int i = 0; i < n; i++) {
        cout << students[i].name << " (" << students[i].id
             << "): " << students[i].total / 3.0 << endl;
    }
    cout << "\nBest student(s):\n";
    for (int i = 0; i < n; i++) {
        if (students[i].total == best)
            cout << students[i].name << " (" << students[i].id
                 << "): " << students[i].total / 3.0 << endl;
    }
    return 0;
}
