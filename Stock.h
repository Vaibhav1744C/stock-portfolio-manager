#ifndef STOCK_H
#define STOCK_H

#include <string>
#include <ctime>

class Stock {
private:
    std::string symbol;
    std::string companyName;
    double currentPrice;
    double previousClose;
    std::time_t lastUpdated;

public:
    Stock(const std::string& sym = "", const std::string& name = "", double price = 0.0);
    
    std::string getSymbol() const { return symbol; }
    std::string getName() const { return companyName; }
    double getPrice() const { return currentPrice; }
    double getPriceChange() const;
    double getPriceChangePercent() const;
    std::string getFormattedPrice() const;
    std::string getFormattedChange() const;
    
    void setPrice(double newPrice);
    void updatePrice(double newPrice);
    void display() const;
};

#endif