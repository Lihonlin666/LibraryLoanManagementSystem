#pragma once
#include "User.h"

class Student : public User
{
public:
    Student(string id, string name);
    virtual string getUserType() const override;
};