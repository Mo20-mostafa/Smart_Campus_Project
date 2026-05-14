#include "Food.h"

Food::Food(int id, std::string name, double price, int stock, std::string expiry)
    : Resource(id, name, price, stock, "Cafeteria Perishables"), expiryDate(expiry) {}

void Food::displayReport() const {
    Resource::displayReport();
    std::cout << " | Expiry: " << expiryDate << std::endl;
}