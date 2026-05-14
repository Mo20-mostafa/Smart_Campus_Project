#include "Resource.h"   //
#include "User.h"       //
#include "OrderItem.h"  //
#include "Order.h"
#include <iostream>

Order::Order(User* user, bool delivery) : customer(user), isDelivery(delivery) {}

void Order::addItem(Resource* res, int qty) {
    if (res->purchase(qty)) {
        items.push_back(OrderItem(res, qty));
    }
}

void Order::printInvoice() const {
    double subtotal = 0;
    std::cout << "\n--- Campus Order Invoice ---\n";
    std::cout << "Customer: " << customer->getName() << " | ID: " << customer->getID() << "\n";
    std::cout << "--------------------------------\n";

    for (const auto& item : items) {
        double itemTotal = item.calculateSubtotal();
        subtotal += itemTotal;
        std::cout << "- " << item.resource->getName() << " (x" << item.quantity << "): " << itemTotal << " L.E\n";
    }

    double discount = customer->calculateDiscount(subtotal);
    double deliveryCharge = isDelivery ? 20.0 : 0.0;
    double total = (subtotal - discount) + deliveryCharge;

    std::cout << "--------------------------------\n";
    std::cout << "Subtotal: " << subtotal << " L.E\n";
    if (discount > 0) std::cout << "Staff Discount (10%): -" << discount << " L.E\n";
    if (isDelivery) std::cout << "Dorm Delivery Fee: +" << deliveryCharge << " L.E\n";
    std::cout << "FINAL TOTAL: " << total << " L.E\n";
    std::cout << "--------------------------------\n";
}