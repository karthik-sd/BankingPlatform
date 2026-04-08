#ifndef INTEREST_SCHEDULER_H
#define INTEREST_SCHEDULER_H

#include <thread>
#include <atomic>
#include "../banking_core/services/BankService.h"

/**
 * @brief Runs a background worker thread to apply interest 
 * periodically across all active accounts safely.
 */
class InterestScheduler {
private:
    BankService& bank;
    std::thread worker;
    std::atomic<bool> running;
    double interestRate;
    int intervalSeconds;

    void run();

public:
    InterestScheduler(BankService& b, double rate, int interval);
    ~InterestScheduler();
    void start();
    void stop();
};

#endif