#include "Media.h"

Media::Media(int id, std::string name, double price, int stock, std::string type)
    : Resource(id, name, price, stock, "Bookstore Media"), mediaType(type) {}

void Media::displayReport() const {
    Resource::displayReport();
    std::cout << " | Media Type: " << mediaType << std::endl;
}