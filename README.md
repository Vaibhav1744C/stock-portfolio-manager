# stock-portfolio-manager
A comprehensive C++ console application for managing stock trading portfolios using advanced Data Structures and Algorithms. Built as a university course project for Data Structures.

## 🚀 Features

### Core Functionality
- **💰 Portfolio Management** - Buy and sell stocks with real-time tracking
- **📊 Profit/Loss Analysis** - Real-time P&L calculations for each holding
- **📝 Transaction History** - Complete audit trail of all trades
- **💵 Cash Management** - Deposit and withdraw funds
- **📈 Market Analytics** - Top gainers/losers and performance metrics

### Advanced Analytics
- **Performance Tracking** - Individual stock and portfolio performance
- **Risk Analysis** - Win/loss ratios and performance statistics
- **Market Trends** - Real-time price change tracking
- **Portfolio Valuation** - Total value calculations

## 🏗️ Data Structures Implemented

| Data Structure | Purpose | Implementation |
|---------------|---------|----------------|
| **Hash Map** | O(1) stock lookups | `std::unordered_map` |
| **Queue** | Transaction history (FIFO) | `std::queue` |
| **Priority Queue** | Top gainers/losers ranking | `std::priority_queue` |
| **Vectors** | Dynamic data storage | `std::vector` |
| **Classes** | Object-oriented design | Custom `Stock`, `Portfolio`, `Transaction` |

## ⚙️ Algorithms Used

- **Sorting Algorithms** - Portfolio organization and ranking
- **Search Algorithms** - Efficient stock lookups
- **Financial Calculations** - P&L, percentage changes, averages
- **Data Processing** - Transaction processing and validation

## 🛠️ Installation & Compilation

### Prerequisites
- C++17 compatible compiler (g++, clang++, or MSVC)
- Standard Template Library (STL)

### Compilation
```bash
# Clone the repository
git clone https://github.com/yourusername/stock-portfolio-manager.git
cd stock-portfolio-manager

# Compile the project
g++ -std=c++17 -O2 main.cpp -o stock-portfolio

# Run the application
./stock-portfolio
