#include "Portfolio.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <queue>
#include <vector>

Portfolio::Holding::Holding(const std::string& sym, int qty, double cost)
    : symbol(sym), quantity(qty), averageCost(cost), 
      firstPurchased(std::time(nullptr)) {}

double Portfolio::Holding::getCurrentValue(double currentPrice) const {
    return quantity * currentPrice;
}

double Portfolio::Holding::getProfitLoss(double currentPrice) const {
    return quantity * (currentPrice - averageCost);
}

double Portfolio::Holding::getProfitLossPercent(double currentPrice) const {
    return averageCost != 0 ? (getProfitLoss(currentPrice) / (averageCost * quantity)) * 100 : 0;
}

void Portfolio::Holding::display(const Stock& stock) const {
    double currentPrice = stock.getPrice();
    double profitLoss = getProfitLoss(currentPrice);
    double profitLossPercent = getProfitLossPercent(currentPrice);
    
    std::string plSign = profitLoss >= 0 ? "+" : "";
    
    std::cout << std::left << std::setw(8) << symbol
              << std::setw(8) << quantity
              << std::setw(12) << std::fixed << std::setprecision(2) << averageCost
              << std::setw(12) << std::fixed << std::setprecision(2) << currentPrice
              << std::setw(15) << std::fixed << std::setprecision(2) << plSign << profitLoss
              << std::setw(12) << std::fixed << std::setprecision(2) << plSign << profitLossPercent << "%"
              << std::endl;
}

Portfolio::Portfolio(const std::string& name, double initialCash)
    : portfolioName(name), cashBalance(initialCash) {}

bool Portfolio::buyStock(const std::string& symbol, const std::string& name, 
                        double price, int quantity, 
                        std::unordered_map<std::string, Stock>& stockDatabase) {
    double totalCost = price * quantity;
    
    if (totalCost > cashBalance) {
        std::cout << "❌ Insufficient funds! Need: $" << totalCost 
                  << ", Available: $" << cashBalance << std::endl;
        return false;
    }

    if (quantity <= 0) {
        std::cout << "❌ Invalid quantity!" << std::endl;
        return false;
    }

    if (stockDatabase.find(symbol) == stockDatabase.end()) {
        stockDatabase[symbol] = Stock(symbol, name, price);
    }

    if (holdings.find(symbol) != holdings.end()) {
        Holding& holding = holdings[symbol];
        double newAverageCost = ((holding.averageCost * holding.quantity) + (price * quantity)) 
                              / (holding.quantity + quantity);
        holding.quantity += quantity;
        holding.averageCost = newAverageCost;
    } else {
        holdings[symbol] = Holding(symbol, quantity, price);
    }

    cashBalance -= totalCost;
    transactionHistory.push(Transaction(symbol, Transaction::BUY, quantity, price));
    
    std::cout << "✅ Successfully bought " << quantity << " shares of " << symbol 
              << " for $" << totalCost << std::endl;
    return true;
}

bool Portfolio::sellStock(const std::string& symbol, double price, int quantity,
                         std::unordered_map<std::string, Stock>& stockDatabase) {
    if (holdings.find(symbol) == holdings.end()) {
        std::cout << "❌ You don't own any shares of " << symbol << std::endl;
        return false;
    }

    Holding& holding = holdings[symbol];
    
    if (holding.quantity < quantity) {
        std::cout << "❌ Insufficient shares! You own " << holding.quantity 
                  << " shares, trying to sell " << quantity << std::endl;
        return false;
    }

    if (quantity <= 0) {
        std::cout << "❌ Invalid quantity!" << std::endl;
        return false;
    }

    double totalValue = price * quantity;
    double profitLoss = quantity * (price - holding.averageCost);

    holding.quantity -= quantity;
    if (holding.quantity == 0) {
        holdings.erase(symbol);
    }

    cashBalance += totalValue;
    transactionHistory.push(Transaction(symbol, Transaction::SELL, quantity, price));
    
    std::string plSign = profitLoss >= 0 ? "+" : "";
    std::cout << "✅ Successfully sold " << quantity << " shares of " << symbol 
              << " for $" << totalValue << " (P&L: " << plSign << profitLoss << ")" << std::endl;
    return true;
}

void Portfolio::depositCash(double amount) {
    if (amount > 0) {
        cashBalance += amount;
        std::cout << "✅ Deposited $" << amount << ". New balance: $" << cashBalance << std::endl;
    } else {
        std::cout << "❌ Invalid deposit amount!" << std::endl;
    }
}

bool Portfolio::withdrawCash(double amount) {
    if (amount > 0 && amount <= cashBalance) {
        cashBalance -= amount;
        std::cout << "✅ Withdrew $" << amount << ". New balance: $" << cashBalance << std::endl;
        return true;
    } else {
        std::cout << "❌ Invalid withdrawal amount or insufficient funds!" << std::endl;
        return false;
    }
}

double Portfolio::getPortfolioValue(const std::unordered_map<std::string, Stock>& stockDatabase) const {
    double totalValue = 0.0;
    for (const auto& pair : holdings) {
        const std::string& symbol = pair.first;
        const Holding& holding = pair.second;
        
        if (stockDatabase.find(symbol) != stockDatabase.end()) {
            double currentPrice = stockDatabase.at(symbol).getPrice();
            totalValue += holding.getCurrentValue(currentPrice);
        }
    }
    return totalValue;
}

double Portfolio::getTotalValue(const std::unordered_map<std::string, Stock>& stockDatabase) const {
    return cashBalance + getPortfolioValue(stockDatabase);
}

std::vector<std::string> Portfolio::getHoldingsSymbols() const {
    std::vector<std::string> symbols;
    for (const auto& pair : holdings) {
        symbols.push_back(pair.first);
    }
    return symbols;
}

bool Portfolio::hasStock(const std::string& symbol) const {
    return holdings.find(symbol) != holdings.end();
}

int Portfolio::getStockQuantity(const std::string& symbol) const {
    auto it = holdings.find(symbol);
    return it != holdings.end() ? it->second.quantity : 0;
}

void Portfolio::displaySummary(const std::unordered_map<std::string, Stock>& stockDatabase) const {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "PORTFOLIO SUMMARY: " << portfolioName << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    double portfolioValue = getPortfolioValue(stockDatabase);
    double totalValue = getTotalValue(stockDatabase);
    
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "💰 Cash Balance:    $" << std::setw(12) << cashBalance << std::endl;
    std::cout << "📈 Portfolio Value: $" << std::setw(12) << portfolioValue << std::endl;
    std::cout << "💵 Total Value:     $" << std::setw(12) << totalValue << std::endl;
    std::cout << "📊 Number of Holdings: " << holdings.size() << std::endl;
    std::cout << "📝 Total Transactions: " << transactionHistory.size() << std::endl;
}

void Portfolio::displayHoldings(const std::unordered_map<std::string, Stock>& stockDatabase) const {
    if (holdings.empty()) {
        std::cout << "\nNo holdings in portfolio.\n";
        return;
    }
    
    std::cout << "\n" << std::string(80, '=') << std::endl;
    std::cout << "CURRENT HOLDINGS" << std::endl;
    std::cout << std::string(80, '=') << std::endl;
    
    std::cout << std::left 
              << std::setw(8) << "Symbol"
              << std::setw(8) << "Shares"
              << std::setw(12) << "Avg Cost"
              << std::setw(12) << "Current"
              << std::setw(15) << "P&L"
              << std::setw(12) << "P&L %"
              << std::endl;
    std::cout << std::string(80, '-') << std::endl;
    
    double totalCost = 0.0;
    double totalValue = 0.0;
    double totalProfitLoss = 0.0;
    
    for (const auto& pair : holdings) {
        const std::string& symbol = pair.first;
        const Holding& holding = pair.second;
        
        if (stockDatabase.find(symbol) != stockDatabase.end()) {
            const Stock& stock = stockDatabase.at(symbol);
            holding.display(stock);
            
            totalCost += holding.averageCost * holding.quantity;
            totalValue += holding.getCurrentValue(stock.getPrice());
            totalProfitLoss += holding.getProfitLoss(stock.getPrice());
        }
    }
    
    std::cout << std::string(80, '-') << std::endl;
    std::cout << std::right;
    std::cout << "Total Investment: $" << std::setw(10) << std::fixed << std::setprecision(2) << totalCost << std::endl;
    std::cout << "Total Value:      $" << std::setw(10) << totalValue << std::endl;
    
    std::string plSign = totalProfitLoss >= 0 ? "+" : "";
    std::cout << "Total P&L:        " << plSign << "$" << std::setw(10) << totalProfitLoss;
    
    double totalPLPercent = totalCost != 0 ? (totalProfitLoss / totalCost) * 100 : 0;
    std::cout << " (" << plSign << std::setw(8) << std::fixed << std::setprecision(2) << totalPLPercent << "%)" << std::endl;
}

void Portfolio::displayTransactionHistory(int count) const {
    if (transactionHistory.empty()) {
        std::cout << "\nNo transactions yet.\n";
        return;
    }
    
    std::cout << "\n" << std::string(80, '=') << std::endl;
    std::cout << "RECENT TRANSACTIONS (Last " << count << ")" << std::endl;
    std::cout << std::string(80, '=') << std::endl;
    
    std::cout << std::left 
              << std::setw(20) << "Timestamp"
              << std::setw(8) << "Symbol"
              << std::setw(6) << "Type"
              << std::setw(6) << "Qty"
              << std::setw(10) << "Price"
              << std::setw(12) << "Total"
              << std::endl;
    std::cout << std::string(80, '-') << std::endl;
    
    std::queue<Transaction> tempQueue = transactionHistory;
    std::vector<Transaction> recentTransactions;
    
    while (!tempQueue.empty() && recentTransactions.size() < count) {
        recentTransactions.push_back(tempQueue.front());
        tempQueue.pop();
    }
    
    for (auto it = recentTransactions.rbegin(); it != recentTransactions.rend(); ++it) {
        it->display();
    }
}

void Portfolio::displayTopGainersLosers(const std::unordered_map<std::string, Stock>& stockDatabase, int count) const {
    std::vector<std::pair<std::string, double>> gainers;
    std::vector<std::pair<std::string, double>> losers;
    
    for (const auto& pair : stockDatabase) {
        const Stock& stock = pair.second;
        double changePercent = stock.getPriceChangePercent();
        
        if (changePercent >= 0) {
            gainers.push_back({stock.getSymbol(), changePercent});
        } else {
            losers.push_back({stock.getSymbol(), changePercent});
        }
    }
    
    std::sort(gainers.begin(), gainers.end(), 
             [](const auto& a, const auto& b) { return a.second > b.second; });
    std::sort(losers.begin(), losers.end(), 
             [](const auto& a, const auto& b) { return a.second < b.second; });
    
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "MARKET ANALYSIS - Top " << count << " Gainers & Losers" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    std::cout << "\n🏆 TOP GAINERS:\n";
    std::cout << std::left << std::setw(8) << "Symbol" << std::setw(15) << "Change %" << std::setw(12) << "Price" << std::endl;
    std::cout << std::string(35, '-') << std::endl;
    
    for (int i = 0; i < std::min(count, (int)gainers.size()); i++) {
        const auto& gainer = gainers[i];
        const Stock& stock = stockDatabase.at(gainer.first);
        std::cout << std::left << std::setw(8) << gainer.first
                  << "+" << std::setw(14) << std::fixed << std::setprecision(2) << gainer.second << "%"
                  << std::setw(12) << stock.getFormattedPrice()
                  << std::endl;
    }
    
    std::cout << "\n📉 TOP LOSERS:\n";
    std::cout << std::left << std::setw(8) << "Symbol" << std::setw(15) << "Change %" << std::setw(12) << "Price" << std::endl;
    std::cout << std::string(35, '-') << std::endl;
    
    for (int i = 0; i < std::min(count, (int)losers.size()); i++) {
        const auto& loser = losers[i];
        const Stock& stock = stockDatabase.at(loser.first);
        std::cout << std::left << std::setw(8) << loser.first
                  << std::setw(15) << std::fixed << std::setprecision(2) << loser.second << "%"
                  << std::setw(12) << stock.getFormattedPrice()
                  << std::endl;
    }
}

void Portfolio::displayPerformanceAnalysis(const std::unordered_map<std::string, Stock>& stockDatabase) const {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "PORTFOLIO PERFORMANCE ANALYSIS" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    if (holdings.empty()) {
        std::cout << "No holdings to analyze.\n";
        return;
    }
    
    std::string bestSymbol, worstSymbol;
    double bestPerformance = -1000.0, worstPerformance = 1000.0;
    double totalInvestment = 0.0;
    int winningStocks = 0, losingStocks = 0;
    
    for (const auto& pair : holdings) {
        const std::string& symbol = pair.first;
        const Holding& holding = pair.second;
        
        if (stockDatabase.find(symbol) != stockDatabase.end()) {
            const Stock& stock = stockDatabase.at(symbol);
            double performance = holding.getProfitLossPercent(stock.getPrice());
            totalInvestment += holding.averageCost * holding.quantity;
            
            if (performance > bestPerformance) {
                bestPerformance = performance;
                bestSymbol = symbol;
            }
            if (performance < worstPerformance) {
                worstPerformance = performance;
                worstSymbol = symbol;
            }
            
            if (performance >= 0) {
                winningStocks++;
            } else {
                losingStocks++;
            }
        }
    }
    
    std::cout << "📊 Performance Overview:\n";
    std::cout << "  - Winning Stocks: " << winningStocks << "\n";
    std::cout << "  - Losing Stocks: " << losingStocks << "\n";
    std::cout << "  - Win Rate: " << std::fixed << std::setprecision(1) 
              << (holdings.size() > 0 ? (winningStocks * 100.0 / holdings.size()) : 0) << "%\n";
    
    if (!bestSymbol.empty()) {
        std::cout << "\n⭐ Best Performer: " << bestSymbol << " (" 
                  << (bestPerformance >= 0 ? "+" : "") << std::fixed << std::setprecision(2) 
                  << bestPerformance << "%)\n";
    }
    
    if (!worstSymbol.empty()) {
        std::cout << "🔻 Worst Performer: " << worstSymbol << " (" 
                  << (worstPerformance >= 0 ? "+" : "") << std::fixed << std::setprecision(2) 
                  << worstPerformance << "%)\n";
    }
}

void Portfolio::clearTransactionHistory() {
    while (!transactionHistory.empty()) {
        transactionHistory.pop();
    }
    std::cout << "✅ Transaction history cleared.\n";
}