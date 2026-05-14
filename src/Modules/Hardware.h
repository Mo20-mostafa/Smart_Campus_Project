#ifndef HARDWARE_H
#define HARDWARE_H

#include "Resource.h"

class Hardware : public Resource {
private:
    int warrantyMonths;

public:
    Hardware(int id, std::string name, double price, int stock, int warranty);
    
    void displayReport() const override;
};

#endif