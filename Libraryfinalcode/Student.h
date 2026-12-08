#pragma once
#include "User.h"

class Student : public User
{
public:
    Student(string id, string name, string dept);
    virtual string getUserType() const override;
};