#include "Hardware.h"

Hardware::Hardware(int id, std::string name, double price, int stock, int warranty)
    : Resource(id, name, price, stock, "Lab Hardware"), warrantyMonths(warranty) {}

void Hardware::displayReport() const {
    Resource::displayReport();
    std::cout << " | Warranty: " << warrantyMonths << " months" << std::endl;
}