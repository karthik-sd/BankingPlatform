#include "TransactionAnalytics.h"

void TransactionAnalytics::recordTransfer(int from, int to, double amount)
{
    transferHistory.push_back({from, to, amount});
}

double TransactionAnalytics::averageTransferAmount()
{
    if(transferHistory.empty()) return 0;
    return totalVolume() / transferHistory.size();
}

int TransactionAnalytics::totalTransfers()
{
    return transferHistory.size();
}

double TransactionAnalytics::maxTransfer()
{
    double maxVal = 0;
    for(const auto& record : transferHistory)
        if(record.amount > maxVal) maxVal = record.amount;
    return maxVal;
}

double TransactionAnalytics::minTransfer()
{
    if(transferHistory.empty()) return 0;

    double minVal = transferHistory[0].amount;
    for(const auto& record : transferHistory)
        if(record.amount < minVal) minVal = record.amount;

    return minVal;
}

double TransactionAnalytics::totalVolume()
{
    double sum = 0;
    for(const auto& record : transferHistory)
        sum += record.amount;
    return sum;
}

int TransactionAnalytics::highValueTransfers(double threshold)
{
    int count = 0;
    for(const auto& record : transferHistory)
        if(record.amount > threshold) count++;
    return count;
}

double TransactionAnalytics::variance()
{
    if(transferHistory.empty()) return 0;

    double avg = averageTransferAmount();
    double var = 0;

    for(const auto& record : transferHistory)
        var += (record.amount - avg) * (record.amount - avg);

    return var / transferHistory.size();
}