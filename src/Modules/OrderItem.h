#ifndef ORDER_ITEM_H
#define ORDER_ITEM_H

#include "Resource.h"

class OrderItem {
public:
    Resource* resource;
    int quantity;

    OrderItem(Resource* res, int qty) : resource(res), quantity(qty) {}

    double calculateSubtotal() const {
        return resource->getPrice() * quantity;
    }
};

#endif