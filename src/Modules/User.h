#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>

class User {
protected:
    std::string name;
    std::string campusID;

public:
    User(std::string name, std::string id) : name(name), campusID(id) {}
    virtual ~User() {}

    std::string getName() const { return name; }
    std::string getID() const { return campusID; } // لازم دي تكون موجودة

    virtual double calculateDiscount(double subtotal) const = 0;
};

#endif