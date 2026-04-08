#ifndef FOREX_ENGINE_H
#define FOREX_ENGINE_H

#include <string>
#include <unordered_map>
#include <stdexcept>
#include <mutex>

class ForexEngine {
private:
    std::unordered_map<std::string, double> baseRatesUSD;
    mutable std::mutex ratesMtx;

public:
    ForexEngine();
    
    // Convert between any two currencies safely
    double convert(double amount, const std::string& fromCurrency, const std::string& toCurrency);
    
    // Update live rates
    void updateRate(const std::string& currency, double newRateToUSD);
};

#endif