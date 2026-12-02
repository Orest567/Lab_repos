#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

enum Specialty {
    COMPUTER_SCIENCE,
    INFORMATICS,
    MATH_AND_ECONOMICS,
    PHYSICS_AND_INFORMATICS,
    LABOR_TRAINING
};

struct StudentA {
    string surname;
    int course;
    Specialty specialty;
    int physics;
    int math;
    int informatics;
};

struct AveragesA {
    double physics;
    double math;
    double informatics;
};

string GetSpecialtyName(Specialty spec) {
    switch (spec) {
    case COMPUTER_SCIENCE:      return "Komp'yterni nauky";
    case INFORMATICS:           return "Informatyka";
    case MATH_AND_ECONOMICS:    return "Matematyka ta ekonomika";
    case PHYSICS_AND_INFORMATICS: return "Fizyka ta informatyka";
    case LABOR_TRAINING:        return "Trudove navchannya";
    default:                    return "Nevidomo";
    }
}

Specialty ReadSpecialty() {
    int choice;
    cout << "Spetsialnist (0 - Komp'yterni nauky, 1 - Informatyka, "
        << "2 - Matematyka ta ekonomika, 3 - Fizyka ta informatyka, "
        << "4 - Trudove navchannya): ";
    cin >> choice;
    if (choice < COMPUTER_SCIENCE || choice > LABOR_TRAINING) {
        return COMPUTER_SCIENCE;
    }
    return static_cast<Specialty>(choice);
}

int ReadStudentCount() {
    int n;
    do {
        cout << "Vvedit kilkist studentiv: ";
        cin >> n;
    } while (n <= 0);
    return n;
}

StudentA* CreateStudentArrayA(int n) {
    return new StudentA[n];
}

void DestroyStudentArrayA(StudentA* students) {
    delete[] students;
}

void InputStudentDataA(StudentA& student, int index) {
    cout << "\nStudent #" << (index + 1) << ":\n";
    cout << "  Prizvyshche: ";
    cin >> student.surname;
    cout << "  Kurs: ";
    cin >> student.course;
    cout << "  ";
    student.specialty = ReadSpecialty();
    cout << "  Otsinka z fizyky: ";
    cin >> student.physics;
    cout << "  Otsinka z matematyky: ";
    cin >> student.math;
    cout << "  Otsinka z informatyky: ";
    cin >> student.informatics;
}

void FillStudentArrayA(StudentA* students, int n) {
    for (int i = 0; i < n; ++i) {
        InputStudentDataA(students[i], i);
    }
}

void PrintTableHeaderA() {
    cout << "\nTablytsya uspishnosti studentiv (Riven A)\n";
    cout << "============================================================================================================\n";
    cout << "|  #  |   Prizvyshche  | Kurs |       Spetsialnist      | Fizyka | Matematyka | Informatyka |\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";
}

void PrintStudentRowA(const StudentA& student, int index) {
    cout << "| " << setw(3) << right << (index + 1) << " "
        << "| " << setw(14) << left << student.surname << " "
        << "| " << setw(4) << right << student.course << " "
        << "| " << setw(25) << left << GetSpecialtyName(student.specialty) << " "
        << "| " << setw(6) << right << student.physics << " "
        << "| " << setw(10) << right << student.math << " "
        << "| " << setw(11) << right << student.informatics << " |\n";
}

void PrintStudentTableA(const StudentA* students, int n) {
    PrintTableHeaderA();
    for (int i = 0; i < n; ++i) {
        PrintStudentRowA(students[i], i);
    }
    cout << "============================================================================================================\n";
}

AveragesA CalculateAveragesA(const StudentA* students, int n) {
    int sumPhysics = 0;
    int sumMath = 0;
    int sumInformatics = 0;

    for (int i = 0; i < n; ++i) {
        sumPhysics += students[i].physics;
        sumMath += students[i].math;
        sumInformatics += students[i].informatics;
    }

    AveragesA avg{};
    avg.physics = static_cast<double>(sumPhysics) / n;
    avg.math = static_cast<double>(sumMath) / n;
    avg.informatics = static_cast<double>(sumInformatics) / n;
    return avg;
}
int CountPhysicsFourOrFiveA(const StudentA* students, int n) {
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (students[i].physics == 4 || students[i].physics == 5) {
            ++count;
        }
    }
    return count;
}

void PrintResultsA(const AveragesA& avg, int physicsCount) {
    cout << fixed << setprecision(2);
    cout << "\nRezultaty opratsyuvannya (Variant 8):\n";
    cout << "1. Seredni baly:\n"
        << "   Fizyka: " << avg.physics << "\n"
        << "   Matematyka: " << avg.math << "\n"
        << "   Informatyka: " << avg.informatics << "\n";
    cout << "2. Kilkist studentiv z otsinkoyu '5' abo '4' z fizyky: " << physicsCount << "\n";
}

int main() {
    int n = ReadStudentCount();
    StudentA* students = CreateStudentArrayA(n);

    FillStudentArrayA(students, n);
    PrintStudentTableA(students, n);

    AveragesA avg = CalculateAveragesA(students, n);
    int physicsCount = CountPhysicsFourOrFiveA(students, n);
    PrintResultsA(avg, physicsCount);

    DestroyStudentArrayA(students);
    return 0;
}