#pragma once
#include "User.h"

class Teacher : public User
{
public:
    Teacher(string id, string name);
    virtual string getUserType() const override;
}; 