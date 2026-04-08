#ifndef RISK_ENGINE_H
#define RISK_ENGINE_H

class RiskEngine
{
public:
    double calculateRiskScore(double amount,int frequency);
    bool isHighRisk(double score);
};

#endif