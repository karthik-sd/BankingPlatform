#include "FraudAnalyzer.h"

void FraudAnalyzer::recordSuspicious(int accountId)
{
    suspiciousCount[accountId]++;
}

bool FraudAnalyzer::detectAnomaly(int accountId, double amount)
{
    if (amount > 50000 || geo.isSuspiciousLocation(accountId))
    {
        recordSuspicious(accountId);
        return true;
    }

    return behavior.unusualFrequency(suspiciousCount[accountId]);
}

double FraudAnalyzer::riskScore(int accountId, double amount)
{
    double score = ml.predictRisk(amount);

    score += suspiciousCount[accountId] * 15;

    if (geo.isSuspiciousLocation(accountId))
        score += 30;

    return score;
}

bool FraudAnalyzer::detectPattern(int accountId)
{
    return suspiciousCount[accountId] >= 2;
}

bool FraudAnalyzer::isHighRisk(int accountId, double amount, int frequency)
{
    return riskScore(accountId, amount) > 75 ||
           behavior.unusualFrequency(frequency);
}