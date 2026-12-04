
#include <iostream>
#include <iomanip>
#include <limits>
#include <cstring>

#include "functions.h"

using namespace std;

int ReadMenuChoice()
{
    int choice;

    cout << "\n========== MENU ==========\n";
    cout << "1. Create binary file\n";
    cout << "2. Display student table\n";
    cout << "3. Physical sorting\n";
    cout << "4. Create index file\n";
    cout << "5. Display index order\n";
    cout << "6. Binary search student\n";
    cout << "0. Exit\n";
    cout << "Your choice: ";

    while (!(cin >> choice) || choice < 0 || choice > 6)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter a number from 0 to 6: ";
    }

    return choice;
}

Specialty ReadSpecialty()
{
    int choice;

    cout << "\nChoose specialty:\n";
    cout << "0 - Computer Science\n";
    cout << "1 - Informatics\n";
    cout << "2 - Mathematics and Economics\n";
    cout << "3 - Physics and Informatics\n";
    cout << "4 - Labor Training\n";
    cout << "Your choice: ";

    while (!(cin >> choice) || choice < 0 || choice > 4)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter a number from 0 to 4: ";
    }

    return static_cast<Specialty>(choice);
}

int ReadPhysicsGrade()
{
    int grade;

    cout << "Enter physics grade (2-5): ";

    while (!(cin >> grade) || grade < 2 || grade > 5)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid grade. Enter a number from 2 to 5: ";
    }

    return grade;
}

void SearchStudent(const char* filename)
{
    char surname[30];

    cout << "Enter student's surname: ";
    cin >> setw(sizeof(surname)) >> surname;

    Specialty specialty = ReadSpecialty();
    int physicsGrade = ReadPhysicsGrade();

    if (BinarySearchStudent(
        filename, surname, specialty, physicsGrade))
    {
        cout << "Student found.\n";
    }
    else
    {
        cout << "Student not found.\n";
    }
}

int main()
{
    char filename[256];

    cout << "Enter binary file name: ";
    cin >> setw(sizeof(filename)) >> filename;

    int choice;

    do
    {
        choice = ReadMenuChoice();

        switch (choice)
        {
        case 1:
            CreateFile(filename);
            break;

        case 2:
            PrintFile(filename);
            break;

        case 3:
            SortFilePhysically(filename);
            break;

        case 4:
            CreateIndexFile(filename);
            break;

        case 5:
            PrintIndexFile(filename);
            break;

        case 6:
            SearchStudent(filename);
            break;

        case 0:
            cout << "Program finished.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
