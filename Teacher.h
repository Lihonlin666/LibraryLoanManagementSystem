#pragma once
#include "User.h"

class Teacher : public User
{
public:
    Teacher(string id, string name, string dept);
    virtual string getUserType() const override;
}; 