#include "Resource.h"

Resource::Resource(int id, std::string name, double price, int stock, std::string cat)
    : id(id), name(name), price(price), stockQuantity(stock), category(cat) {}

void Resource::restock(int amount) {
    if (amount > 0) stockQuantity += amount;
}

bool Resource::purchase(int amount) {

    if (amount <= stockQuantity) {
        stockQuantity -= amount;
        return true;
    }
    std::cout << "Transaction Blocked: Not enough stock for " << name << "!" << std::endl;
    return false;
}

void Resource::displayReport() const {
    std::cout << "[" << category << "] ID: " << id 
              << " | Name: " << name 
              << " | Price: " << price << " L.E"
              << " | Available: " << stockQuantity << std::endl;
}

bool Resource::operator>(const Resource& other) const {

    return this->price > other.price;
}