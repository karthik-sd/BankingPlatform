#ifndef TRANSACTION_ANALYTICS_H
#define TRANSACTION_ANALYTICS_H

#include <vector>

struct AnalyticsRecord {
    int from;
    int to;
    double amount;
};

class TransactionAnalytics
{
private:
    std::vector<AnalyticsRecord> transferHistory;

public:
    void recordTransfer(int from, int to, double amount);
    double averageTransferAmount();
    int totalTransfers();
    double maxTransfer();
    double minTransfer();
    double variance();
    int highValueTransfers(double threshold);
    double totalVolume();
};

#endif