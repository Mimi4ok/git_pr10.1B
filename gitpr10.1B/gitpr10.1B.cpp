// gitpr10.1B.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

enum Specialnist
{
    CS, INF, MATH_ECON, PHYS_INF, LABOR
};

union ThirdGrade
{
    int programming;
    int numerical_methods;
    int pedagogy;
};

struct StudentB
{
    string prizv;
    int kurs;
    Specialnist spec;
    int fiz;
    int mat;

    ThirdGrade tg;
};

string SpecToString(Specialnist s)
{
    switch (s)
    {
    case CS: return "Computer Science";
    case INF: return "Informatics";
    case MATH_ECON: return "Math & Economy";
    case PHYS_INF: return "Physics & Informatics";
    case LABOR: return "Labor Education";
    }
    return "";
}

void InputStudents(StudentB* arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "\nStudent #" << i + 1 << endl;
        cout << "Surname: ";
        cin >> arr[i].prizv;

        cout << "Course: ";
        cin >> arr[i].kurs;

        int s;
        cout << "Specialty (0-CS,1-INF,2-MATH_ECON,3-PHYS_INF,4-LABOR): ";
        cin >> s;
        arr[i].spec = (Specialnist)s;

        cout << "Physics grade: ";
        cin >> arr[i].fiz;

        cout << "Math grade: ";
        cin >> arr[i].mat;

        if (arr[i].spec == CS)
        {
            cout << "Programming grade: ";
            cin >> arr[i].tg.programming;
        }
        else if (arr[i].spec == INF)
        {
            cout << "Numerical methods grade: ";
            cin >> arr[i].tg.numerical_methods;
        }
        else
        {
            cout << "Pedagogy grade: ";
            cin >> arr[i].tg.pedagogy;
        }
    }
}

void PrintTable(StudentB* arr, int n)
{
    const int wNo = 5, wSurname = 15, wCourse = 8, wSpec = 22,
        wFiz = 10, wMat = 10, wProg = 12, wNum = 12, wPed = 12;

    int tableWidth = wNo + wSurname + wCourse + wSpec + wFiz + wMat + wProg + wNum + wPed + 20;

    cout << string(tableWidth, '-') << endl;

    cout << "| " << setw(wNo) << left << "No"
        << "| " << setw(wSurname) << left << "Surname"
        << "| " << setw(wCourse) << left << "Course"
        << "| " << setw(wSpec) << left << "Specialty"
        << "| " << setw(wFiz) << left << "Physics"
        << "| " << setw(wMat) << left << "Math"
        << "| " << setw(wProg) << left << "Prog"
        << "| " << setw(wNum) << left << "NumMeth"
        << "| " << setw(wPed) << left << "Pedag"
        << " |" << endl;

    cout << string(tableWidth, '-') << endl;

    for (int i = 0; i < n; i++)
    {
        cout << "| " << setw(wNo) << left << i + 1
            << "| " << setw(wSurname) << left << arr[i].prizv
            << "| " << setw(wCourse) << left << arr[i].kurs
            << "| " << setw(wSpec) << left << SpecToString(arr[i].spec)
            << "| " << setw(wFiz) << left << arr[i].fiz
            << "| " << setw(wMat) << left << arr[i].mat;

        if (arr[i].spec == CS)
        {
            cout << "| " << setw(wProg) << left << arr[i].tg.programming
                << "| " << setw(wNum) << left << "-"
                << "| " << setw(wPed) << left << "-";
        }
        else if (arr[i].spec == INF)
        {
            cout << "| " << setw(wProg) << left << "-"
                << "| " << setw(wNum) << left << arr[i].tg.numerical_methods
                << "| " << setw(wPed) << left << "-";
        }
        else
        {
            cout << "| " << setw(wProg) << left << "-"
                << "| " << setw(wNum) << left << "-"
                << "| " << setw(wPed) << left << arr[i].tg.pedagogy;
        }

        cout << " |" << endl;
    }

    cout << string(tableWidth, '-') << endl;
}

void PrintExcellentStudents(StudentB* arr, int n)
{
    cout << "\nStudents with excellent grades (all = 5):\n";

    for (int i = 0; i < n; i++)
    {
        bool ok = (arr[i].fiz == 5 && arr[i].mat == 5);

        if (arr[i].spec == CS)
            ok &= arr[i].tg.programming == 5;
        else if (arr[i].spec == INF)
            ok &= arr[i].tg.numerical_methods == 5;
        else
            ok &= arr[i].tg.pedagogy == 5;

        if (ok)
            cout << arr[i].prizv << endl;
    }
}

double PercentAbove45(StudentB* arr, int n)
{
    int cnt = 0;

    for (int i = 0; i < n; i++)
    {
        double third;

        if (arr[i].spec == CS)
            third = arr[i].tg.programming;
        else if (arr[i].spec == INF)
            third = arr[i].tg.numerical_methods;
        else
            third = arr[i].tg.pedagogy;

        double avg = (arr[i].fiz + arr[i].mat + third) / 3.0;

        if (avg > 4.5)
            cnt++;
    }

    return 100.0 * cnt / n;
}

int main()
{
    int n;
    cout << "Number of students: ";
    cin >> n;

    StudentB* arr = new StudentB[n];

    InputStudents(arr, n);
    PrintTable(arr, n);

    cout << "\n1) List of excellent students:\n";
    PrintExcellentStudents(arr, n);

    cout << "\n2) Percentage of students with an average grade > 4.5: "
        << PercentAbove45(arr, n) << "%";

    delete[] arr;
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
