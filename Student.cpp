#include "Student.h"

Student::Student(string id, string name) :User(id, name, 3)
{
}

string Student::getUserType() const
{
    return "S";
}