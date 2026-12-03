#include <iostream>
#include <iomanip>
#include <cstring>

using namespace std;

enum Specialty {
    COMPUTER_SCIENCE = 1,
    INFORMATICS,
    MATH_AND_ECONOMICS,
    PHYSICS_AND_INFORMATICS,
    LABOR_TRAINING
};

union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct StudentB {
    char surname[64];
    int course;
    Specialty specialty;
    int physics;
    int math;
    ThirdGrade thirdGrade;
};

const char* GetSpecialtyName(Specialty spec) {
    switch (spec) {
    case COMPUTER_SCIENCE:      return "Kompiuterni nauky";
    case INFORMATICS:           return "Informatyka";
    case MATH_AND_ECONOMICS:    return "Matematyka ta ekonomika";
    case PHYSICS_AND_INFORMATICS: return "Fizyka ta informatyka";
    case LABOR_TRAINING:        return "Trudove navchannia";
    default:                    return "";
    }
}

int GetThirdGrade(const StudentB& s) {
    if (s.specialty == COMPUTER_SCIENCE) return s.thirdGrade.programming;
    if (s.specialty == INFORMATICS) return s.thirdGrade.numericalMethods;
    return s.thirdGrade.pedagogy;
}

void SetThirdGrade(StudentB& s, int grade) {
    if (s.specialty == COMPUTER_SCIENCE) s.thirdGrade.programming = grade;
    else if (s.specialty == INFORMATICS) s.thirdGrade.numericalMethods = grade;
    else s.thirdGrade.pedagogy = grade;
}

void InputStudents(StudentB* a, int n) {
    for (int i = 0; i < n; i++) {
        cout << "\nStudent " << i + 1 << ":\n";
        cout << "Prizvyshche: ";
        cin >> a[i].surname;
        cout << "Kurs: ";
        cin >> a[i].course;

        int sp;
        cout << "Spetsialnist (1-KN, 2-Inf, 3-MatEkon, 4-FizInf, 5-Trud): ";
        cin >> sp;
        a[i].specialty = (Specialty)sp;

        cout << "Otsinka z fizyky: ";
        cin >> a[i].physics;
        cout << "Otsinka z matematyky: ";
        cin >> a[i].math;

        int g3;
        cout << "Otsinka z 3-ho predmetu: ";
        cin >> g3;
        SetThirdGrade(a[i], g3);
    }
}

void PrintRow(int num, const StudentB& s) {
    int g3 = GetThirdGrade(s);
    cout << left
        << setw(4) << num
        << setw(16) << s.surname
        << setw(6) << s.course
        << setw(25) << GetSpecialtyName(s.specialty)
        << setw(8) << s.physics
        << setw(11) << s.math;

    if (s.specialty == COMPUTER_SCIENCE)
        cout << setw(15) << g3 << setw(16) << "-" << setw(12) << "-";
    else if (s.specialty == INFORMATICS)
        cout << setw(15) << "-" << setw(16) << g3 << setw(12) << "-";
    else
        cout << setw(15) << "-" << setw(16) << "-" << setw(12) << g3;

    cout << "\n";
}

void PrintTable(const StudentB* a, int n, const char* title) {
    cout << "\n--- " << title << " ---\n";
    cout << left
        << setw(4) << "No"
        << setw(16) << "Prizvyshche"
        << setw(6) << "Kurs"
        << setw(25) << "Spetsialnist"
        << setw(8) << "Fizyka"
        << setw(11) << "Mat-ka"
        << setw(15) << "Prohramuv."
        << setw(16) << "Chys. metody"
        << setw(12) << "Pedahohika"
        << "\n";

    for (int i = 0; i < n; i++) {
        PrintRow(i + 1, a[i]);
    }
}

// 1) kurs zrostannia; 2) 3-i predmet zrostannia; 3) prizvyshche spadannia
int CompareStudents(const StudentB& a, const StudentB& b) {
    if (a.course != b.course)
        return (a.course < b.course) ? -1 : 1;

    int ga = GetThirdGrade(a);
    int gb = GetThirdGrade(b);
    if (ga != gb)
        return (ga < gb) ? -1 : 1;

    int cmp = strcmp(a.surname, b.surname);
    if (cmp != 0)
        return (cmp > 0) ? -1 : 1;

    return 0;
}

void SortPhysical(StudentB* a, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (CompareStudents(a[j], a[i]) < 0) {
                StudentB tmp = a[i];
                a[i] = a[j];
                a[j] = tmp;
            }
        }
    }
}

void BuildIndexArray(const StudentB* a, int* idx, int n) {
    for (int i = 0; i < n; i++) idx[i] = i;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (CompareStudents(a[idx[j]], a[idx[i]]) < 0) {
                int tmp = idx[i];
                idx[i] = idx[j];
                idx[j] = tmp;
            }
        }
    }
}

void PrintByIndex(const StudentB* a, const int* idx, int n, const char* title) {
    cout << "\n--- " << title << " ---\n";
    cout << left
        << setw(4) << "No"
        << setw(16) << "Prizvyshche"
        << setw(6) << "Kurs"
        << setw(25) << "Spetsialnist"
        << setw(8) << "Fizyka"
        << setw(11) << "Mat-ka"
        << setw(15) << "Prohramuv."
        << setw(16) << "Chys. metody"
        << setw(12) << "Pedahohika"
        << "\n";

    for (int i = 0; i < n; i++) {
        PrintRow(i + 1, a[idx[i]]);
    }
}

int CompareKey(const StudentB& item, int course, int g3, const char* surname) {
    if (item.course != course)
        return (item.course < course) ? -1 : 1;

    int itemG3 = GetThirdGrade(item);
    if (itemG3 != g3)
        return (itemG3 < g3) ? -1 : 1;

    int cmp = strcmp(item.surname, surname);
    if (cmp != 0)
        return (cmp > 0) ? -1 : 1;

    return 0;
}

int BinSearch(const StudentB* a, int n, int course, int g3, const char* surname) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        int cmp = CompareKey(a[m], course, g3, surname);
        if (cmp == 0) return m;
        if (cmp < 0) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

int main() {
    int n;
    cout << "Kilkist studentiv: ";
    cin >> n;

    StudentB* students = new StudentB[n];
    InputStudents(students, n);

    int choice;
    do {
        cout << "\n1 - Vvesty masyv zanovo\n"
            << "2 - Vyvesty tablytsiu\n"
            << "3 - Fizychne vporiadkuvannia\n"
            << "4 - Indeksne vporiadkuvannia\n"
            << "5 - Binarnyi poshuk\n"
            << "0 - Vykhid\n"
            << "Vybir: ";
        cin >> choice;

        if (choice == 1) {
            delete[] students;
            cout << "Kilkist studentiv: ";
            cin >> n;
            students = new StudentB[n];
            InputStudents(students, n);
        }
        else if (choice == 2) {
            PrintTable(students, n, "Tablytsia studentiv");
        }
        else if (choice == 3) {
            SortPhysical(students, n);
            PrintTable(students, n, "Pislia fizychnoho sortuvannia");
        }
        else if (choice == 4) {
            int* idx = new int[n];
            BuildIndexArray(students, idx, n);
            PrintByIndex(students, idx, n, "Indeksne vporiadkuvannia");
            delete[] idx;
        }
        else if (choice == 5) {
            int course, g3;
            char surname[64];
            cout << "Kurs: ";
            cin >> course;
            cout << "Otsinka z 3-ho predmetu: ";
            cin >> g3;
            cout << "Prizvyshche: ";
            cin >> surname;

            int pos = BinSearch(students, n, course, g3, surname);
            if (pos != -1) cout << "Znaydeno na pozytsii " << pos + 1 << "\n";
            else cout << "Ne znaydeno\n";
        }
    } while (choice != 0);

    delete[] students;
    return 0;
}