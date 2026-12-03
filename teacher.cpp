#include "Teacher.h"

Teacher::Teacher(string id, string name) :User(id, name, 5)
{
}

string Teacher::getUserType() const
{
    return "T";
}