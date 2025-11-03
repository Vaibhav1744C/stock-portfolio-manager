#include "Transaction.h"
#include <iostream>
#include <iomanip>
#include <sstream>

Transaction::Transaction(const std::string& sym, Type t, int qty, double pr)
    : stockSymbol(sym), type(t), quantity(qty), price(pr), 
      timestamp(std::time(nullptr)) {}

std::string Transaction::getTypeString() const {
    return type == BUY ? "BUY" : "SELL";
}

std::string Transaction::getFormattedTimestamp() const {
    char buffer[80];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&timestamp));
    return std::string(buffer);
}

void Transaction::display() const {
    std::cout << std::left 
              << std::setw(20) << getFormattedTimestamp()
              << std::setw(8) << stockSymbol
              << std::setw(6) << getTypeString()
              << std::setw(6) << quantity
              << std::setw(10) << std::fixed << std::setprecision(2) << price
              << std::setw(12) << std::fixed << std::setprecision(2) << getTotalValue()
              << std::endl;
}

std::string Transaction::toString() const {
    std::stringstream ss;
    ss << getFormattedTimestamp() << " - " << stockSymbol << " " 
       << getTypeString() << " " << quantity << " @ $" 
       << std::fixed << std::setprecision(2) << price 
       << " (Total: $" << getTotalValue() << ")";
    return ss.str();
}