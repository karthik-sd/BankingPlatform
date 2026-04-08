#include "ForexEngine.h"

ForexEngine::ForexEngine() {
    // Default base rates against USD
    baseRatesUSD["USD"] = 1.0;
    baseRatesUSD["EUR"] = 0.92;
    baseRatesUSD["GBP"] = 0.79;
    baseRatesUSD["JPY"] = 150.20;
    baseRatesUSD["INR"] = 83.10;
}

double ForexEngine::convert(double amount, const std::string& fromCurrency, const std::string& toCurrency) {
    if (amount < 0) throw std::invalid_argument("Negative amount");

    std::lock_guard<std::mutex> lock(ratesMtx);
    
    if (baseRatesUSD.find(fromCurrency) == baseRatesUSD.end() || 
        baseRatesUSD.find(toCurrency) == baseRatesUSD.end()) {
        throw std::invalid_argument("Currency not supported");
    }

    // Convert to USD first, then to target currency
    double amountInUSD = amount / baseRatesUSD[fromCurrency];
    return amountInUSD * baseRatesUSD[toCurrency];
}

void ForexEngine::updateRate(const std::string& currency, double newRateToUSD) {
    if (newRateToUSD <= 0) throw std::invalid_argument("Invalid rate");
    
    std::lock_guard<std::mutex> lock(ratesMtx);
    baseRatesUSD[currency] = newRateToUSD;
}