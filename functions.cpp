
#include "functions.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>
#include <string>
#include <cstring>

using namespace std;

const char* GetSpecialtyName(Specialty specialty)
{
    switch (specialty)
    {
    case ComputerScience: return "Computer Science";
    case Informatics: return "Informatics";
    case MathematicsEconomics: return "Math and Economics";
    case PhysicsInformatics: return "Physics and Informatics";
    case LaborTraining: return "Labor Training";
    default: return "Unknown";
    }
}

int GetThirdGrade(const Student& student)
{
    switch (student.specialty)
    {
    case ComputerScience:
        return student.thirdGrade.programming;
    case Informatics:
        return student.thirdGrade.numericalMethods;
    default:
        return student.thirdGrade.pedagogy;
    }
}

int CompareStudents(const Student& first, const Student& second)
{
    if (first.physics != second.physics)
        return first.physics < second.physics ? -1 : 1;

    int specialtyResult = strcmp(
        GetSpecialtyName(first.specialty),
        GetSpecialtyName(second.specialty));

    if (specialtyResult != 0)
        return specialtyResult < 0 ? -1 : 1;

    int surnameResult = strcmp(first.surname, second.surname);

    if (surnameResult != 0)
        return surnameResult < 0 ? -1 : 1;

    return 0;
}

long long CountRecords(ifstream& file)
{
    file.clear();
    file.seekg(0, ios::end);

    return static_cast<long long>(file.tellg()) /
        static_cast<long long>(sizeof(Student));
}

bool ReadStudentAt(ifstream& file, long long position, Student& student)
{
    file.clear();
    file.seekg(position * sizeof(Student), ios::beg);

    return static_cast<bool>(
        file.read(reinterpret_cast<char*>(&student), sizeof(Student)));
}

bool ReadStudentAt(fstream& file, long long position, Student& student)
{
    file.clear();
    file.seekg(position * sizeof(Student), ios::beg);

    return static_cast<bool>(
        file.read(reinterpret_cast<char*>(&student), sizeof(Student)));
}

bool WriteStudentAt(
    fstream& file,
    long long position,
    const Student& student)
{
    file.clear();
    file.seekp(position * sizeof(Student), ios::beg);

    return static_cast<bool>(
        file.write(reinterpret_cast<const char*>(&student), sizeof(Student)));
}

void SwapStudentRecords(fstream& file, long long firstPosition,
    long long secondPosition)
{
    if (firstPosition == secondPosition)
        return;

    Student first{}, second{};

    if (!ReadStudentAt(file, firstPosition, first) ||
        !ReadStudentAt(file, secondPosition, second))
    {
        return;
    }

    WriteStudentAt(file, firstPosition, second);
    WriteStudentAt(file, secondPosition, first);
}

void CreateFile(const char* filename)
{
    ofstream file(filename, ios::binary);

    if (!file)
    {
        cout << "Cannot create file.\n";
        return;
    }

    int count;

    cout << "Enter number of students: ";
    cin >> count;

    while (cin.fail() || count <= 0)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter a positive number: ";
        cin >> count;
    }

    for (int i = 0; i < count; i++)
    {
        Student student{};

        cout << "\nStudent " << i + 1 << '\n';

        cout << "Surname: ";
        cin >> setw(sizeof(student.surname)) >> student.surname;

        cout << "Course (1-6): ";
        cin >> student.course;

        while (cin.fail() || student.course < 1 ||
            student.course > 6)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter course from 1 to 6: ";
            cin >> student.course;
        }

        cout << "Specialty:\n"
            << "0 - Computer Science\n"
            << "1 - Informatics\n"
            << "2 - Mathematics and Economics\n"
            << "3 - Physics and Informatics\n"
            << "4 - Labor Training\n"
            << "Your choice: ";

        int choice;
        cin >> choice;

        while (cin.fail() || choice < 0 || choice > 4)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter a number from 0 to 4: ";
            cin >> choice;
        }

        student.specialty = static_cast<Specialty>(choice);

        cout << "Physics grade (2-5): ";
        cin >> student.physics;

        while (cin.fail() || student.physics < 2 ||
            student.physics > 5)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter a grade from 2 to 5: ";
            cin >> student.physics;
        }

        cout << "Mathematics grade (2-5): ";
        cin >> student.mathematics;

        while (cin.fail() || student.mathematics < 2 ||
            student.mathematics > 5)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter a grade from 2 to 5: ";
            cin >> student.mathematics;
        }

        int thirdGrade;

        cout << "Third subject grade (2-5): ";
        cin >> thirdGrade;

        while (cin.fail() || thirdGrade < 2 ||
            thirdGrade > 5)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter a grade from 2 to 5: ";
            cin >> thirdGrade;
        }

        switch (student.specialty)
        {
        case ComputerScience:
            student.thirdGrade.programming = thirdGrade;
            break;

        case Informatics:
            student.thirdGrade.numericalMethods = thirdGrade;
            break;

        default:
            student.thirdGrade.pedagogy = thirdGrade;
            break;
        }

        file.write(
            reinterpret_cast<const char*>(&student),
            sizeof(Student));

        if (!file)
        {
            cout << "Error writing to file.\n";
            return;
        }
    }

    cout << "\nFile created successfully.\n";
}

void PrintFile(const char* filename)
{
    ifstream file(filename, ios::binary);

    if (!file)
    {
        cout << "Cannot open file.\n";
        return;
    }

    const int widths[] = { 5, 16, 8, 27, 10, 12, 14, 19, 10 };
    const int columns = 9;

    auto printBorder = [&]()
        {
            cout << '+';

            for (int i = 0; i < columns; i++)
                cout << string(widths[i], '-') << '+';

            cout << '\n';
        };

    auto printCell = [](const string& value, int width)
        {
            cout << ' ' << left << setw(width - 1) << value << '|';
        };

    cout << "\nSTUDENT RECORDS\n";

    printBorder();

    cout << '|';
    printCell("No.", widths[0]);
    printCell("Surname", widths[1]);
    printCell("Course", widths[2]);
    printCell("Specialty", widths[3]);
    printCell("Physics", widths[4]);
    printCell("Mathematics", widths[5]);
    printCell("Programming", widths[6]);
    printCell("Numerical methods", widths[7]);
    printCell("Pedagogy", widths[8]);
    cout << '\n';

    printBorder();

    Student student{};
    int number = 0;

    while (file.read(
        reinterpret_cast<char*>(&student), sizeof(Student)))
    {
        number++;

        string programming = "-";
        string numerical = "-";
        string pedagogy = "-";

        if (student.specialty == ComputerScience)
            programming = to_string(student.thirdGrade.programming);
        else if (student.specialty == Informatics)
            numerical = to_string(student.thirdGrade.numericalMethods);
        else
            pedagogy = to_string(student.thirdGrade.pedagogy);

        cout << '|';
        printCell(to_string(number), widths[0]);
        printCell(student.surname, widths[1]);
        printCell(to_string(student.course), widths[2]);
        printCell(GetSpecialtyName(student.specialty), widths[3]);
        printCell(to_string(student.physics), widths[4]);
        printCell(to_string(student.mathematics), widths[5]);
        printCell(programming, widths[6]);
        printCell(numerical, widths[7]);
        printCell(pedagogy, widths[8]);
        cout << '\n';

        printBorder();
    }
}

void SortFilePhysically(const char* filename)
{
    fstream file(filename, ios::binary | ios::in | ios::out);

    if (!file)
    {
        cout << "Cannot open file for sorting.\n";
        return;
    }

    file.seekg(0, ios::end);

    long long count = static_cast<long long>(file.tellg()) /
        static_cast<long long>(sizeof(Student));

    for (long long i = 0; i < count - 1; i++)
    {
        for (long long j = 0; j < count - i - 1; j++)
        {
            Student first{}, second{};

            if (!ReadStudentAt(file, j, first) ||
                !ReadStudentAt(file, j + 1, second))
            {
                cout << "Error reading records.\n";
                return;
            }

            if (CompareStudents(first, second) > 0)
                SwapStudentRecords(file, j, j + 1);
        }
    }

    cout << "Physical sorting completed.\n";
}

long long ReadIndexAt(fstream& file, long long position)
{
    long long index = -1;

    file.clear();
    file.seekg(position * sizeof(long long), ios::beg);
    file.read(reinterpret_cast<char*>(&index), sizeof(long long));

    return index;
}

void WriteIndexAt(fstream& file, long long position, long long index)
{
    file.clear();
    file.seekp(position * sizeof(long long), ios::beg);
    file.write(reinterpret_cast<const char*>(&index), sizeof(long long));
}

void SwapIndexEntries(fstream& file, long long firstPosition,
    long long secondPosition)
{
    long long first = ReadIndexAt(file, firstPosition);
    long long second = ReadIndexAt(file, secondPosition);

    WriteIndexAt(file, firstPosition, second);
    WriteIndexAt(file, secondPosition, first);
}

void CreateIndexFile(const char* filename)
{
    ifstream dataFile(filename, ios::binary);

    if (!dataFile)
    {
        cout << "Cannot open data file.\n";
        return;
    }

    long long count = CountRecords(dataFile);
    string indexFilename = string(filename) + ".idx";

    ofstream createIndex(indexFilename, ios::binary);

    if (!createIndex)
    {
        cout << "Cannot create index file.\n";
        return;
    }

    for (long long i = 0; i < count; i++)
    {
        createIndex.write(
            reinterpret_cast<const char*>(&i), sizeof(long long));
    }

    createIndex.close();

    fstream indexFile(indexFilename, ios::binary | ios::in | ios::out);

    if (!indexFile)
    {
        cout << "Cannot open index file for sorting.\n";
        return;
    }

    for (long long i = 0; i < count - 1; i++)
    {
        for (long long j = 0; j < count - i - 1; j++)
        {
            long long firstIndex = ReadIndexAt(indexFile, j);
            long long secondIndex = ReadIndexAt(indexFile, j + 1);

            Student first{}, second{};

            if (!ReadStudentAt(dataFile, firstIndex, first) ||
                !ReadStudentAt(dataFile, secondIndex, second))
            {
                cout << "Error reading data records.\n";
                return;
            }

            if (CompareStudents(first, second) > 0)
                SwapIndexEntries(indexFile, j, j + 1);
        }
    }

    cout << "Index file created and sorted: "
        << indexFilename << '\n';
}

void PrintIndexFile(const char* filename)
{
    string indexFilename = string(filename) + ".idx";

    ifstream indexFile(indexFilename, ios::binary);
    ifstream dataFile(filename, ios::binary);

    if (!indexFile || !dataFile)
    {
        cout << "Cannot open data or index file.\n";
        return;
    }

    cout << "\nINDEX ORDER:\n";

    long long position = 0;
    long long recordIndex;

    while (indexFile.read(
        reinterpret_cast<char*>(&recordIndex), sizeof(long long)))
    {
        Student student{};

        if (!ReadStudentAt(dataFile, recordIndex, student))
        {
            cout << "Error reading indexed record.\n";
            return;
        }

        cout << ++position << ". " << student.surname
            << ", Physics: " << student.physics
            << ", Specialty: " << GetSpecialtyName(student.specialty)
            << '\n';
    }
}

bool BinarySearchStudent(
    const char* filename,
    const char* surname,
    Specialty specialty,
    int physicsGrade)
{
    string indexFilename = string(filename) + ".idx";

    ifstream indexFile(indexFilename, ios::binary);
    ifstream dataFile(filename, ios::binary);

    if (!indexFile || !dataFile)
        return false;

    indexFile.seekg(0, ios::end);

    long long count = static_cast<long long>(indexFile.tellg()) /
        static_cast<long long>(sizeof(long long));

    Student target{};
    strcpy_s(target.surname, sizeof(target.surname), surname);
    target.specialty = specialty;
    target.physics = physicsGrade;

    long long left = 0;
    long long right = count - 1;

    while (left <= right)
    {
        long long middle = left + (right - left) / 2;
        long long recordIndex = -1;

        indexFile.clear();
        indexFile.seekg(middle * sizeof(long long), ios::beg);

        if (!indexFile.read(
            reinterpret_cast<char*>(&recordIndex), sizeof(long long)))
        {
            return false;
        }

        Student current{};

        if (!ReadStudentAt(dataFile, recordIndex, current))
            return false;

        int comparison = CompareStudents(current, target);

        if (comparison == 0)
            return true;

        if (comparison < 0)
            left = middle + 1;
        else
            right = middle - 1;
    }

    return false;
}
