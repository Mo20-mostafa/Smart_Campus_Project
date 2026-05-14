#ifndef RESOURCE_H
#define RESOURCE_H

#include <iostream>
#include <string>

class Resource {
protected:
    int id;
    std::string name;
    double price;
    int stockQuantity;
    std::string category;

public:
    Resource(int id, std::string name, double price, int stock, std::string cat);
    
    virtual ~Resource() {}


    std::string getName() const { return name; }


    int getId() const { return id; }
    double getPrice() const { return price; }
    int getStock() const { return stockQuantity; }

    void restock(int amount);
    bool purchase(int amount);

    virtual void displayReport() const;

    bool operator>(const Resource& other) const;
};

#endif