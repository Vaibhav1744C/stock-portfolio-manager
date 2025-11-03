#ifndef PORTFOLIOMANAGER_H
#define PORTFOLIOMANAGER_H

#include <unordered_map>
#include <vector>
#include <string>
#include "Stock.h"
#include "Portfolio.h"

class PortfolioManager {
private:
    std::unordered_map<std::string, Stock> stockDatabase;
    Portfolio portfolio;
    
    void displayMainMenu();
    void handleBuyStock();
    void handleSellStock();
    void handleViewPortfolio();
    void handleViewTransactions();
    void handleViewAnalytics();
    void handleUpdatePrices();
    void handleAddStock();
    void handleDepositWithdraw();
    
    void initializeSampleData();
    void displayStockDatabase() const;
    bool validateQuantity(int quantity) const;
    bool validatePrice(double price) const;
    double getRandomPriceChange(double currentPrice);
    
public:
    PortfolioManager();
    void run();
};

#endif