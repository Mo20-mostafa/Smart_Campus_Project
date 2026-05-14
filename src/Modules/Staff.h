#ifndef STAFF_H
#define STAFF_H

#include "User.h"

class Staff : public User {
public:
    Staff(std::string name, std::string id) : User(name, id) {}

    double calculateDiscount(double subtotal) const override {
        return subtotal * 0.10;
    }
};

#endif