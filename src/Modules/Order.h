#ifndef ORDER_H
#define ORDER_H

#include <vector>
#include "User.h"
#include "OrderItem.h"

class Order {
private:
    User* customer;
    std::vector<OrderItem> items;
    bool isDelivery;

public:
    Order(User* user, bool delivery);
    void addItem(Resource* res, int qty);
    void printInvoice() const;
};

#endif