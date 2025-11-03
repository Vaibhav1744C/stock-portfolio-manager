#include "Stock.h"
#include <iostream>
#include <iomanip>
#include <sstream>

Stock::Stock(const std::string& sym, const std::string& name, double price)
    : symbol(sym), companyName(name), currentPrice(price), previousClose(price), 
      lastUpdated(std::time(nullptr)) {}

double Stock::getPriceChange() const {
    return currentPrice - previousClose;
}

double Stock::getPriceChangePercent() const {
    return previousClose != 0 ? (getPriceChange() / previousClose) * 100 : 0;
}

std::string Stock::getFormattedPrice() const {
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2) << "$" << currentPrice;
    return ss.str();
}

std::string Stock::getFormattedChange() const {
    std::stringstream ss;
    double change = getPriceChange();
    double percent = getPriceChangePercent();
    std::string sign = change >= 0 ? "+" : "";
    ss << std::fixed << std::setprecision(2) 
       << sign << change << " (" << sign << percent << "%)";
    return ss.str();
}

void Stock::setPrice(double newPrice) {
    currentPrice = newPrice;
    lastUpdated = std::time(nullptr);
}

void Stock::updatePrice(double newPrice) {
    previousClose = currentPrice;
    currentPrice = newPrice;
    lastUpdated = std::time(nullptr);
}

void Stock::display() const {
    std::cout << std::left << std::setw(8) << symbol 
              << std::setw(25) << companyName 
              << std::setw(10) << getFormattedPrice()
              << std::setw(20) << getFormattedChange()
              << std::endl;
}