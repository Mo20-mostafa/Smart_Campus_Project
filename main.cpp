#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <typeinfo>
#include "src/Modules/Hardware.h"
#include "src/Modules/Food.h"
#include "src/Modules/Media.h"
#include "src/Modules/Order.h"
#include "src/Modules/Staff.h"
#include "src/Modules/Student.h"
#include "src/Modules/Payment.h"


void saveInventory(const std::vector<Resource*>& inventory) {
    std::ofstream outFile("inventory.txt");
    if (outFile.is_open()) {
        for (auto res : inventory) {
            std::string type = "RESOURCE";
            if (dynamic_cast<Hardware*>(res)) type = "HARDWARE";
            else if (dynamic_cast<Food*>(res)) type = "FOOD";
            else if (dynamic_cast<Media*>(res)) type = "MEDIA";

            outFile << type << "," << res->getId() << "," << res->getName() << ","
                    << res->getPrice() << "," << res->getStock() << "\n";
        }
        outFile.close();
        std::cout << "\n[SYSTEM]: Data saved to inventory.txt successfully.\n";
    }
}


void loadInventory(std::vector<Resource*>& inventory) {
    std::ifstream inFile("inventory.txt");
    if (!inFile.is_open()) return;

    std::string line;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::string type, id, name, price, stock;

        std::getline(ss, type, ',');
        std::getline(ss, id, ',');
        std::getline(ss, name, ',');
        std::getline(ss, price, ',');
        std::getline(ss, stock, ',');

        if (id.empty()) continue;

        if (type == "HARDWARE")
            inventory.push_back(new Hardware(std::stoi(id), name, std::stod(price), std::stoi(stock), 12));
        else if (type == "FOOD")
            inventory.push_back(new Food(std::stoi(id), name, std::stod(price), std::stoi(stock), "2026-01-01"));
        else if (type == "MEDIA")
            inventory.push_back(new Media(std::stoi(id), name, std::stod(price), std::stoi(stock), "Standard Edition"));
    }
    inFile.close();
    std::cout << "[SYSTEM]: Inventory loaded from file.\n";
}

int main() {
    std::vector<Resource*> inventory;

    loadInventory(inventory);

    if (inventory.empty()) {
        inventory.push_back(new Hardware(101, "Dell Laptop", 45000, 5, 24));
        inventory.push_back(new Food(201, "Chicken Meal", 150, 30, "2025-12-01"));
        inventory.push_back(new Media(301, "C++ Programming", 800, 10, "Hardcover"));
    }

    int choice = 0;
    while (choice != 4) {
        std::cout << "\n========== SMART CAMPUS MENU ==========\n";
        std::cout << "1. View All Products (Inventory)\n";
        std::cout << "2. Create New Order (Purchase)\n";
        std::cout << "3. Compare Two Items (Price Logic)\n";
        std::cout << "4. Save & Exit\n";
        std::cout << "=======================================\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        try {
            if (choice == 1) {
                std::cout << "\n--- Current Campus Inventory ---\n";
                for (auto res : inventory) {
                    res->displayReport();
                    std::cout << "------------------------\n";
                }
            }
            else if (choice == 2) {
                Staff drAhmed("Dr. Ahmed", "STAFF_001");
                Order order(&drAhmed, true);

                std::cout << "\nEnter Product ID to buy: ";
                int prodId, qty;
                std::cin >> prodId;
                std::cout << "Enter Quantity: ";
                std::cin >> qty;

                bool found = false;
                for (auto res : inventory) {
                    if (res->getId() == prodId) {
                        order.addItem(res, qty);
                        found = true;
                    }
                }

                if (found) {
                    order.printInvoice();
                    std::cout << "\nEnter 16-digit card number for payment: ";
                    std::string card; std::cin >> card;
                    if (Payment::validateCard(card)) {
                        std::cout << "Payment Successful! Thank you.\n";
                    }
                } else {
                    std::cout << "[ERROR]: Product ID not found!\n";
                }
            }
            else if (choice == 3) {
                if (inventory.size() >= 2) {
                    std::cout << "\nComparing first two items cost:\n";
                    if (*inventory[0] > *inventory[1]) {
                        std::cout << ">> " << inventory[0]->getName() << " is more expensive.\n";
                    } else {
                        std::cout << ">> " << inventory[1]->getName() << " is more expensive.\n";
                    }
                } else {
                    std::cout << "Not enough items to compare.\n";
                }
            }
        } catch (const std::exception& e) {
            std::cerr << "\n[!] SYSTEM ALERT: " << e.what() << "\n";
        }
    }

    saveInventory(inventory);

    for (auto res : inventory) delete res;

    return 0;
}