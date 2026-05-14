#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <fstream>
#include <sstream>
#include <vector>
#include <typeinfo>

// استدعاء الموديولات الخاصة بمشروعك
#include "src/Modules/Hardware.h"
#include "src/Modules/Food.h"
#include "src/Modules/Media.h"
#include "src/Modules/Order.h"
#include "src/Modules/Staff.h"
#include "src/Modules/Payment.h"

// 1. دالة حفظ البيانات (نفس الكود بتاعك بالظبط)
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
    }
}

// 2. دالة تحميل البيانات (نفس الكود بتاعك بالظبط)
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
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    std::vector<Resource*> inventory;
    loadInventory(inventory);

    if (inventory.empty()) {
        inventory.push_back(new Hardware(101, "Dell Laptop", 45000, 5, 24));
        inventory.push_back(new Food(201, "Chicken Meal", 150, 30, "2025-12-01"));
        inventory.push_back(new Media(301, "C++ Programming", 800, 10, "Hardcover"));
    }

    // --- إعداد واجهة Qt ---
    QWidget window;
    window.setWindowTitle("Smart Campus System - GUI");
    window.resize(800, 500);
    window.setStyleSheet("background-color: #f5f5f5; font-family: Segoe UI;");

    QVBoxLayout *mainLayout = new QVBoxLayout(&window);

    QLabel *header = new QLabel("Campus Inventory Management");
    header->setStyleSheet("font-size: 20px; font-weight: bold; color: #333; margin: 10px;");
    header->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(header);

    QTableWidget *table = new QTableWidget(0, 4);
    table->setHorizontalHeaderLabels({"ID", "Name", "Price (EGP)", "Stock"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setStyleSheet("background-color: white;");
    mainLayout->addWidget(table);

    // دالة تحديث الجدول
    auto refreshUI = [&]() {
        table->setRowCount(0);
        for (int i = 0; i < inventory.size(); ++i) {
            table->insertRow(i);
            table->setItem(i, 0, new QTableWidgetItem(QString::number(inventory[i]->getId())));
            table->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(inventory[i]->getName())));
            table->setItem(i, 2, new QTableWidgetItem(QString::number(inventory[i]->getPrice())));
            table->setItem(i, 3, new QTableWidgetItem(QString::number(inventory[i]->getStock())));
        }
    };
    refreshUI();

    QHBoxLayout *btnLayout = new QHBoxLayout();
    QPushButton *btnBuy = new QPushButton("Create New Order");
    QPushButton *btnSave = new QPushButton("Save & Exit");

    btnBuy->setStyleSheet("background-color: #2ecc71; color: white; padding: 10px; font-weight: bold;");
    btnSave->setStyleSheet("background-color: #e74c3c; color: white; padding: 10px; font-weight: bold;");

    btnLayout->addWidget(btnBuy);
    btnLayout->addWidget(btnSave);
    mainLayout->addLayout(btnLayout);

    // --- الربط بالـ Logic بتاعك ---

    QObject::connect(btnBuy, &QPushButton::clicked, [&]() {
        bool ok;
        int prodId = QInputDialog::getInt(&window, "Order", "Enter Product ID:", 0, 0, 1000, 1, &ok);
        if (!ok) return;

        int qty = QInputDialog::getInt(&window, "Order", "Enter Quantity:", 1, 1, 100, 1, &ok);
        if (!ok) return;

        try {
            bool found = false;
            for (auto res : inventory) {
                if (res->getId() == prodId) {
                    Staff drAhmed("Dr. Ahmed", "STAFF_001");
                    Order order(&drAhmed, true);

                    order.addItem(res, qty);

                    QString card = QInputDialog::getText(&window, "Payment", "Enter 16-digit card:");
                    if (Payment::validateCard(card.toStdString())) {
                        QMessageBox::information(&window, "Success", "Payment Successful!");
                        refreshUI(); // تحديث الجدول عشان المخزن نقص
                    }
                    found = true;
                    break;
                }
            }
            if (!found) QMessageBox::critical(&window, "Error", "Product ID not found!");
        } catch (const std::exception& e) {
            QMessageBox::warning(&window, "System Alert", e.what());
        }
    });

    QObject::connect(btnSave, &QPushButton::clicked, [&]() {
        saveInventory(inventory);
        window.close();
    });

    window.show();
    int result = app.exec();

    for (auto res : inventory) delete res;
    return result;
}