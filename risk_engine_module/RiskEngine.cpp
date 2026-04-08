#include "RiskEngine.h"

double RiskEngine::calculateRiskScore(double amount,int frequency)
{
    double score = 0;

    if(amount > 100000) score += 80;
    else if(amount > 50000) score += 50;

    score += frequency * 5;

    return score;
}

bool RiskEngine::isHighRisk(double score)
{
    return score > 70;
}