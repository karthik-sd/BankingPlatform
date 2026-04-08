#ifndef FRAUD_ANALYZER_H
#define FRAUD_ANALYZER_H

#include <unordered_map>
#include "BehaviorAnalyzer.h"
#include "GeoLocationChecker.h"
#include "MLScoreSimulator.h"

class FraudAnalyzer {
private:
    std::unordered_map<int, int> suspiciousCount;

    BehaviorAnalyzer behavior;
    GeoLocationChecker geo;
    MLScoreSimulator ml;

public:
    bool detectAnomaly(int accountId, double amount);
    void recordSuspicious(int accountId);   // ✅ FIX ADDED

    double riskScore(int accountId, double amount);
    bool detectPattern(int accountId);
    bool isHighRisk(int accountId, double amount, int frequency);
};

#endif