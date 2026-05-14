#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

class Student : public User {
public:
    Student(std::string name, std::string id) : User(name, id) {}

    double calculateDiscount(double subtotal) const override {
        return 0.0;
    }
};

#endif