#include <iostream>
#include <cstdlib>
#include <ctime>
#include "PortfolioManager.h"

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    try {
        PortfolioManager manager;
        manager.run();
    } catch (const std::exception& e) {
        std::cerr << "❌ Error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "❌ Unknown error occurred!" << std::endl;
        return 1;
    }
    
    return 0;
}