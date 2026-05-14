#ifndef PAYMENT_H
#define PAYMENT_H

#include <string>
#include <stdexcept>
#include <cctype>

class Payment {
public:
    static bool validateCard(std::string cardNumber) {
        if (cardNumber.length() != 16) {
            throw std::invalid_argument("Error: Card number must be exactly 16 digits!");
        }

        for (char c : cardNumber) {
            if (!isdigit(c)) {
                throw std::invalid_argument("Error: Card must contain only numbers!");
            }
        }
        return true;
    }
};

#endif