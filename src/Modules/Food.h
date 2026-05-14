#ifndef FOOD_H
#define FOOD_H

#include "Resource.h"

class Food : public Resource {
private:
    std::string expiryDate;

public:
    Food(int id, std::string name, double price, int stock, std::string expiry);
    
    void displayReport() const override;
};

#endif