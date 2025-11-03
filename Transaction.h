#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <ctime>

class Transaction {
public:
    enum Type { BUY, SELL };
    
private:
    std::string stockSymbol;
    Type type;
    int quantity;
    double price;
    std::time_t timestamp;

public:
    Transaction(const std::string& sym = "", Type t = BUY, int qty = 0, double pr = 0.0);
    
    std::string getSymbol() const { return stockSymbol; }
    Type getType() const { return type; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }
    std::string getTypeString() const;
    std::string getFormattedTimestamp() const;
    double getTotalValue() const { return quantity * price; }
    
    void display() const;
    std::string toString() const;
};

#endif