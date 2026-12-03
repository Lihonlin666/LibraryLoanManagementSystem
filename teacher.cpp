#include "Teacher.h"

Teacher::Teacher(string id, string name, string dept) :User(id, name, dept, 5)
{
}

string Teacher::getUserType() const
{
    return "T";
}