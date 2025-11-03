#include "PortfolioManager.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <ctime>

PortfolioManager::PortfolioManager() {
    initializeSampleData();
}

void PortfolioManager::initializeSampleData() {
    stockDatabase = {
        {"AAPL", Stock("AAPL", "Apple Inc.", 150.0)},
        {"GOOGL", Stock("GOOGL", "Alphabet Inc.", 2750.0)},
        {"MSFT", Stock("MSFT", "Microsoft Corporation", 305.0)},
        {"TSLA", Stock("TSLA", "Tesla Inc.", 210.0)},
        {"AMZN", Stock("AMZN", "Amazon.com Inc.", 3300.0)},
        {"NVDA", Stock("NVDA", "NVIDIA Corporation", 450.0)},
        {"META", Stock("META", "Meta Platforms Inc.", 320.0)},
        {"NFLX", Stock("NFLX", "Netflix Inc.", 380.0)}
    };
    
    std::cout << "✅ Sample stock database initialized with " << stockDatabase.size() << " stocks.\n";
}

void PortfolioManager::displayMainMenu() {
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "📈 STOCK PORTFOLIO MANAGER" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    std::cout << "1. View Portfolio Summary" << std::endl;
    std::cout << "2. Buy Stock" << std::endl;
    std::cout << "3. Sell Stock" << std::endl;
    std::cout << "4. View Transaction History" << std::endl;
    std::cout << "5. View Market Analysis" << std::endl;
    std::cout << "6. View Performance Analytics" << std::endl;
    std::cout << "7. Update Stock Prices" << std::endl;
    std::cout << "8. Add New Stock to Database" << std::endl;
    std::cout << "9. Deposit/Withdraw Cash" << std::endl;
    std::cout << "10. View All Stocks" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    std::cout << "Enter your choice: ";
}

void PortfolioManager::run() {
    int choice;
    
    std::cout << "🚀 Welcome to Stock Portfolio Manager!" << std::endl;
    std::cout << "Initial cash balance: $" << portfolio.getCashBalance() << std::endl;
    
    do {
        displayMainMenu();
        std::cin >> choice;
        
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        switch (choice) {
            case 1:
                handleViewPortfolio();
                break;
            case 2:
                handleBuyStock();
                break;
            case 3:
                handleSellStock();
                break;
            case 4:
                handleViewTransactions();
                break;
            case 5:
                handleViewAnalytics();
                break;
            case 6:
                portfolio.displayPerformanceAnalysis(stockDatabase);
                break;
            case 7:
                handleUpdatePrices();
                break;
            case 8:
                handleAddStock();
                break;
            case 9:
                handleDepositWithdraw();
                break;
            case 10:
                displayStockDatabase();
                break;
            case 0:
                std::cout << "👋 Thank you for using Stock Portfolio Manager!\n";
                break;
            default:
                std::cout << "❌ Invalid choice! Please try again.\n";
        }
        
        if (choice != 0) {
            std::cout << "\nPress Enter to continue...";
            std::cin.get();
        }
        
    } while (choice != 0);
}

void PortfolioManager::handleViewPortfolio() {
    portfolio.displaySummary(stockDatabase);
    portfolio.displayHoldings(stockDatabase);
}

void PortfolioManager::handleBuyStock() {
    std::cout << "\n" << std::string(40, '=') << std::endl;
    std::cout << "BUY STOCK" << std::endl;
    std::cout << std::string(40, '=') << std::endl;
    
    displayStockDatabase();
    
    std::string symbol, name;
    double price;
    int quantity;
    
    std::cout << "\nEnter stock symbol: ";
    std::getline(std::cin, symbol);
    
    for (char& c : symbol) {
        c = std::toupper(c);
    }
    
    if (stockDatabase.find(symbol) != stockDatabase.end()) {
        const Stock& stock = stockDatabase[symbol];
        name = stock.getName();
        price = stock.getPrice();
        std::cout << "Stock found: " << name << " - Current price: $" << price << std::endl;
    } else {
        std::cout << "Stock not in database. Enter company name: ";
        std::getline(std::cin, name);
        std::cout << "Enter current price: $";
        std::cin >> price;
        std::cin.ignore();
    }
    
    std::cout << "Enter quantity: ";
    std::cin >> quantity;
    std::cin.ignore();
    
    if (validateQuantity(quantity) && validatePrice(price)) {
        portfolio.buyStock(symbol, name, price, quantity, stockDatabase);
    }
}

void PortfolioManager::handleSellStock() {
    std::cout << "\n" << std::string(40, '=') << std::endl;
    std::cout << "SELL STOCK" << std::endl;
    std::cout << std::string(40, '=') << std::endl;
    
    auto holdings = portfolio.getHoldingsSymbols();
    if (holdings.empty()) {
        std::cout << "You don't own any stocks to sell.\n";
        return;
    }
    
    std::cout << "Your current holdings:\n";
    for (const auto& symbol : holdings) {
        int qty = portfolio.getStockQuantity(symbol);
        std::cout << "  " << symbol << ": " << qty << " shares\n";
    }
    
    std::string symbol;
    double price;
    int quantity;
    
    std::cout << "\nEnter stock symbol to sell: ";
    std::getline(std::cin, symbol);
    
    for (char& c : symbol) {
        c = std::toupper(c);
    }
    
    if (!portfolio.hasStock(symbol)) {
        std::cout << "❌ You don't own any shares of " << symbol << std::endl;
        return;
    }
    
    if (stockDatabase.find(symbol) != stockDatabase.end()) {
        price = stockDatabase[symbol].getPrice();
        std::cout << "Current market price: $" << price << std::endl;
    } else {
        std::cout << "Enter selling price: $";
        std::cin >> price;
        std::cin.ignore();
    }
    
    int maxQuantity = portfolio.getStockQuantity(symbol);
    std::cout << "Enter quantity (max: " << maxQuantity << "): ";
    std::cin >> quantity;
    std::cin.ignore();
    
    if (validateQuantity(quantity) && validatePrice(price)) {
        if (quantity <= maxQuantity) {
            portfolio.sellStock(symbol, price, quantity, stockDatabase);
        } else {
            std::cout << "❌ You only own " << maxQuantity << " shares of " << symbol << std::endl;
        }
    }
}

void PortfolioManager::handleViewTransactions() {
    int count;
    std::cout << "Enter number of recent transactions to display (default 10): ";
    std::string input;
    std::getline(std::cin, input);
    
    if (input.empty()) {
        count = 10;
    } else {
        count = std::stoi(input);
    }
    
    portfolio.displayTransactionHistory(count);
}

void PortfolioManager::handleViewAnalytics() {
    int count;
    std::cout << "Enter number of top gainers/losers to display (default 5): ";
    std::string input;
    std::getline(std::cin, input);
    
    if (input.empty()) {
        count = 5;
    } else {
        count = std::stoi(input);
    }
    
    portfolio.displayTopGainersLosers(stockDatabase, count);
}

void PortfolioManager::handleUpdatePrices() {
    std::cout << "\n" << std::string(40, '=') << std::endl;
    std::cout << "UPDATE STOCK PRICES" << std::endl;
    std::cout << std::string(40, '=') << std::endl;
    
    for (auto& pair : stockDatabase) {
        Stock& stock = pair.second;
        double oldPrice = stock.getPrice();
        double newPrice = getRandomPriceChange(oldPrice);
        stock.updatePrice(newPrice);
        
        std::cout << pair.first << ": $" << oldPrice << " → $" << newPrice;
        double change = newPrice - oldPrice;
        if (change >= 0) {
            std::cout << " (+" << change << ")" << std::endl;
        } else {
            std::cout << " (" << change << ")" << std::endl;
        }
    }
    std::cout << "✅ All stock prices updated!\n";
}

void PortfolioManager::handleAddStock() {
    std::cout << "\n" << std::string(40, '=') << std::endl;
    std::cout << "ADD NEW STOCK" << std::endl;
    std::cout << std::string(40, '=') << std::endl;
    
    std::string symbol, name;
    double price;
    
    std::cout << "Enter stock symbol: ";
    std::getline(std::cin, symbol);
    
    for (char& c : symbol) {
        c = std::toupper(c);
    }
    
    if (stockDatabase.find(symbol) != stockDatabase.end()) {
        std::cout << "❌ Stock " << symbol << " already exists in database!\n";
        return;
    }
    
    std::cout << "Enter company name: ";
    std::getline(std::cin, name);
    
    std::cout << "Enter current price: $";
    std::cin >> price;
    std::cin.ignore();
    
    if (validatePrice(price)) {
        stockDatabase[symbol] = Stock(symbol, name, price);
        std::cout << "✅ Stock " << symbol << " added to database!\n";
    }
}

void PortfolioManager::handleDepositWithdraw() {
    std::cout << "\n" << std::string(40, '=') << std::endl;
    std::cout << "CASH MANAGEMENT" << std::endl;
    std::cout << std::string(40, '=') << std::endl;
    
    std::cout << "Current cash balance: $" << portfolio.getCashBalance() << std::endl;
    std::cout << "1. Deposit Cash\n";
    std::cout << "2. Withdraw Cash\n";
    std::cout << "Choose option: ";
    
    int option;
    std::cin >> option;
    std::cin.ignore();
    
    double amount;
    std::cout << "Enter amount: $";
    std::cin >> amount;
    std::cin.ignore();
    
    if (option == 1) {
        portfolio.depositCash(amount);
    } else if (option == 2) {
        portfolio.withdrawCash(amount);
    } else {
        std::cout << "❌ Invalid option!\n";
    }
}

void PortfolioManager::displayStockDatabase() const {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "AVAILABLE STOCKS" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    std::cout << std::left << std::setw(8) << "Symbol" << std::setw(25) << "Company Name" 
              << std::setw(10) << "Price" << std::setw(20) << "Change" << std::endl;
    std::cout << std::string(60, '-') << std::endl;
    
    for (const auto& pair : stockDatabase) {
        pair.second.display();
    }
}

bool PortfolioManager::validateQuantity(int quantity) const {
    if (quantity <= 0) {
        std::cout << "❌ Quantity must be positive!\n";
        return false;
    }
    return true;
}

bool PortfolioManager::validatePrice(double price) const {
    if (price <= 0) {
        std::cout << "❌ Price must be positive!\n";
        return false;
    }
    return true;
}

double PortfolioManager::getRandomPriceChange(double currentPrice) {
    double changePercent = (std::rand() % 1000 - 500) / 10000.0;
    return currentPrice * (1 + changePercent);
}