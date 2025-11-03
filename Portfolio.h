#ifndef PORTFOLIO_H
#define PORTFOLIO_H

#include <string>
#include <unordered_map>
#include <queue>
#include <vector>
#include "Stock.h"
#include "Transaction.h"

class Portfolio {
private:
    struct Holding {
        std::string symbol;
        int quantity;
        double averageCost;
        std::time_t firstPurchased;
        
        Holding(const std::string& sym = "", int qty = 0, double cost = 0.0);
        double getCurrentValue(double currentPrice) const;
        double getProfitLoss(double currentPrice) const;
        double getProfitLossPercent(double currentPrice) const;
        void display(const Stock& stock) const;
    };

    std::unordered_map<std::string, Holding> holdings;
    std::queue<Transaction> transactionHistory;
    double cashBalance;
    std::string portfolioName;

public:
    Portfolio(const std::string& name = "My Portfolio", double initialCash = 10000.0);
    
    bool buyStock(const std::string& symbol, const std::string& name, 
                  double price, int quantity, 
                  std::unordered_map<std::string, Stock>& stockDatabase);
    bool sellStock(const std::string& symbol, double price, int quantity,
                   std::unordered_map<std::string, Stock>& stockDatabase);
    void depositCash(double amount);
    bool withdrawCash(double amount);
    
    double getCashBalance() const { return cashBalance; }
    double getPortfolioValue(const std::unordered_map<std::string, Stock>& stockDatabase) const;
    double getTotalValue(const std::unordered_map<std::string, Stock>& stockDatabase) const;
    std::vector<std::string> getHoldingsSymbols() const;
    bool hasStock(const std::string& symbol) const;
    int getStockQuantity(const std::string& symbol) const;
    
    void displaySummary(const std::unordered_map<std::string, Stock>& stockDatabase) const;
    void displayHoldings(const std::unordered_map<std::string, Stock>& stockDatabase) const;
    void displayTransactionHistory(int count = 10) const;
    void displayTopGainersLosers(const std::unordered_map<std::string, Stock>& stockDatabase, 
                                 int count = 5) const;
    void displayPerformanceAnalysis(const std::unordered_map<std::string, Stock>& stockDatabase) const;
    
    void clearTransactionHistory();
    std::string getName() const { return portfolioName; }
};

#endif