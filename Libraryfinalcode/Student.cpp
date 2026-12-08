#include "Student.h"

Student::Student(string id, string name, string dept) :User(id, name, dept, 3)
{
}

string Student::getUserType() const
{
    return "S";
}