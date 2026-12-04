
#ifndef FUNCTIONS_H
#define FUNCTIONS_H

enum Specialty
{
    ComputerScience,
    Informatics,
    MathematicsEconomics,
    PhysicsInformatics,
    LaborTraining
};

union ThirdGrade
{
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct Student
{
    char surname[30];
    int course;
    Specialty specialty;
    int physics;
    int mathematics;
    ThirdGrade thirdGrade;
};

void CreateFile(const char* filename);
void PrintFile(const char* filename);
void SortFilePhysically(const char* filename);
void CreateIndexFile(const char* filename);
void PrintIndexFile(const char* filename);
bool BinarySearchStudent(
    const char* filename,
    const char* surname,
    Specialty specialty,
    int physicsGrade);

const char* GetSpecialtyName(Specialty specialty);
int CompareStudents(const Student& first, const Student& second);
int GetThirdGrade(const Student& student);

#endif
