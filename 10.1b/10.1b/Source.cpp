#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

enum Specialty {
    COMPUTER_SCIENCE = 0,
    INFORMATICS = 1,
    MATH_AND_ECONOMICS = 2,
    PHYSICS_AND_INFORMATICS = 3,
    LABOR_TRAINING = 4
};

union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct StudentB {
    char surname[50];
    int course;
    Specialty specialty;
    int physics;
    int math;
    ThirdGrade thirdGrade;
};

struct AveragesB {
    double physics;
    double math;
    double programming;
    double numericalMethods;
    double pedagogy;
};

int ReadStudentCount() {
    int n = 0;
    do {
        cout << "Vvedit kilkist studentiv (> 0): ";
        cin >> n;
        if (cin.fail() || n <= 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Pomylka! Vvedit dodatne tsile chyslo.\n";
            n = 0;
        }
    } while (n <= 0);
    cin.ignore(10000, '\n');
    return n;
}

StudentB* CreateStudentArrayB(int n) {
    return new StudentB[n];
}

void DestroyStudentArrayB(StudentB* students) {
    delete[] students;
}

const char* GetSpecialtyName(Specialty spec) {
    switch (spec) {
    case COMPUTER_SCIENCE:
        return "Kompyuterni nauky";
    case INFORMATICS:
        return "Informatyka";
    case MATH_AND_ECONOMICS:
        return "Matematyka ta ekonomika";
    case PHYSICS_AND_INFORMATICS:
        return "Fizyka ta informatyka";
    case LABOR_TRAINING:
        return "Trudove navchannya";
    default:
        return "Nepravylno";
    }
}

Specialty ReadSpecialty() {
    int choice = -1;
    do {
        cout << "Oberit spetsialnist:\n"
            << "  0 - Kompyuterni nauky (3-y predmet: prohramuvannya)\n"
            << "  1 - Informatyka (3-y predmet: chyselni metody)\n"
            << "  2 - Matematyka ta ekonomika (3-y predmet: pedahohika)\n"
            << "  3 - Fizyka ta informatyka (3-y predmet: pedahohika)\n"
            << "  4 - Trudove navchannya (3-y predmet: pedahohika)\n"
            << "Vash vybir (0..4): ";
        cin >> choice;
        if (cin.fail() || choice < 0 || choice > 4) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Pomylka! Vvedit chyslo vid 0 do 4.\n";
            choice = -1;
        }
    } while (choice < 0 || choice > 4);
    cin.ignore(10000, '\n');
    return static_cast<Specialty>(choice);
}

int ReadGrade(const char* subjectLabel) {
    int grade = 0;
    do {
        cout << "  Otsinka z " << subjectLabel << " (2..5): ";
        cin >> grade;
        if (cin.fail() || grade < 2 || grade > 5) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "  Pomylka! Otsinka maye buty vid 2 do 5.\n";
            grade = 0;
        }
    } while (grade < 2 || grade > 5);
    cin.ignore(10000, '\n');
    return grade;
}

void InputStudentDataB(StudentB& student, int index) {
    cout << "\n--- Student #" << (index + 1) << " ---\n";
    cout << "  Prizvyshche (latynytsyu): ";
    cin.getline(student.surname, 50);

    do {
        cout << "  Kurs (1..6): ";
        cin >> student.course;
        if (cin.fail() || student.course < 1 || student.course > 6) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "  Pomylka! Kurs maye buty vid 1 do 6.\n";
            student.course = 0;
        }
    } while (student.course < 1 || student.course > 6);
    cin.ignore(10000, '\n');

    student.specialty = ReadSpecialty();
    student.physics = ReadGrade("fizyky");
    student.math = ReadGrade("matematyky");

    if (student.specialty == COMPUTER_SCIENCE) {
        student.thirdGrade.programming = ReadGrade("prohramuvannya");
    }
    else if (student.specialty == INFORMATICS) {
        student.thirdGrade.numericalMethods = ReadGrade("chyselnykh metodiv");
    }
    else {
        student.thirdGrade.pedagogy = ReadGrade("pedahohiky");
    }
}

void FillStudentArrayB(StudentB* students, int n) {
    for (int i = 0; i < n; ++i) {
        InputStudentDataB(students[i], i);
    }
}

void PrintTableHeaderB() {
    cout << "\nTablytsya uspishnosti studentiv (Riven B, Variant 8)\n";
    cout << string(128, '-') << "\n";
    cout << left
        << setw(4) << "No"
        << setw(16) << "Prizvyshche"
        << setw(6) << "Kurs"
        << setw(26) << "Spetsialnist"
        << setw(8) << "Fiz"
        << setw(8) << "Mat"
        << setw(14) << "Prohram."
        << setw(14) << "Chys.met."
        << setw(14) << "Pedahoh."
        << "\n";
    cout << string(128, '-') << "\n";
}

void PrintStudentRowB(const StudentB& student, int index) {
    cout << left
        << setw(4) << (index + 1)
        << setw(16) << student.surname
        << setw(6) << student.course
        << setw(26) << GetSpecialtyName(student.specialty)
        << setw(8) << student.physics
        << setw(8) << student.math;

    if (student.specialty == COMPUTER_SCIENCE) {
        cout << setw(14) << student.thirdGrade.programming
            << setw(14) << "-"
            << setw(14) << "-";
    }
    else if (student.specialty == INFORMATICS) {
        cout << setw(14) << "-"
            << setw(14) << student.thirdGrade.numericalMethods
            << setw(14) << "-";
    }
    else {
        cout << setw(14) << "-"
            << setw(14) << "-"
            << setw(14) << student.thirdGrade.pedagogy;
    }

    cout << "\n";
}

void PrintStudentTableB(const StudentB* students, int n) {
    PrintTableHeaderB();
    for (int i = 0; i < n; ++i) {
        PrintStudentRowB(students[i], i);
    }
    cout << string(128, '-') << "\n";
}

AveragesB CalculateAveragesB(const StudentB* students, int n) {
    AveragesB avg{};
    if (n <= 0) {
        return avg;
    }

    int sumPhysics = 0;
    int sumMath = 0;

    int sumProg = 0, cntProg = 0;
    int sumNum = 0, cntNum = 0;
    int sumPed = 0, cntPed = 0;

    for (int i = 0; i < n; ++i) {
        sumPhysics += students[i].physics;
        sumMath += students[i].math;

        if (students[i].specialty == COMPUTER_SCIENCE) {
            sumProg += students[i].thirdGrade.programming;
            ++cntProg;
        }
        else if (students[i].specialty == INFORMATICS) {
            sumNum += students[i].thirdGrade.numericalMethods;
            ++cntNum;
        }
        else {
            sumPed += students[i].thirdGrade.pedagogy;
            ++cntPed;
        }
    }

    avg.physics = static_cast<double>(sumPhysics) / n;
    avg.math = static_cast<double>(sumMath) / n;
    avg.programming = (cntProg > 0) ? (static_cast<double>(sumProg) / cntProg) : 0.0;
    avg.numericalMethods = (cntNum > 0) ? (static_cast<double>(sumNum) / cntNum) : 0.0;
    avg.pedagogy = (cntPed > 0) ? (static_cast<double>(sumPed) / cntPed) : 0.0;

    return avg;
}

int CountPhysicsFourOrFiveB(const StudentB* students, int n) {
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (students[i].physics == 4 || students[i].physics == 5) {
            ++count;
        }
    }
    return count;
}

void PrintResultsB(const AveragesB& avg, int physicsCount) {
    cout << fixed << setprecision(2);
    cout << "\nRezultaty opratsyuvannya (Riven B, Variant 8):\n";
    cout << "\n1. Seredni baly po predmetakh:\n"
        << "   Fizyka:            " << avg.physics << "\n"
        << "   Matematyka:        " << avg.math << "\n"
        << "   Prohramuvannya:    " << avg.programming << "\n"
        << "   Chyselni metody:   " << avg.numericalMethods << "\n"
        << "   Pedahohika:        " << avg.pedagogy << "\n";
    cout << "2. Kilkist studentiv z otsinkoyu '5' abo '4' z fizyky: " << physicsCount << "\n";
}

int main() {
    int n = ReadStudentCount();
    StudentB* students = CreateStudentArrayB(n);

    FillStudentArrayB(students, n);
    PrintStudentTableB(students, n);

    AveragesB avg = CalculateAveragesB(students, n);
    int physicsCount = CountPhysicsFourOrFiveB(students, n);

    PrintResultsB(avg, physicsCount);

    DestroyStudentArrayB(students);
    students = nullptr;

    return 0;
}
