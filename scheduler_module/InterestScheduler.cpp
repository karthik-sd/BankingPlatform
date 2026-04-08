#include "InterestScheduler.h"
#include <chrono>
#include <iostream>

InterestScheduler::InterestScheduler(BankService& b, double rate, int interval)
    : bank(b), running(false), interestRate(rate), intervalSeconds(interval) {}

InterestScheduler::~InterestScheduler() {
    stop();
}

void InterestScheduler::start() {
    if (!running.exchange(true)) {
        worker = std::thread(&InterestScheduler::run, this);
        std::cout << "[SCHEDULER] Started background interest daemon." << std::endl;
    }
}

void InterestScheduler::stop() {
    if (running.exchange(false)) {
        if (worker.joinable()) {
            worker.join();
        }
        std::cout << "[SCHEDULER] Stopped background interest daemon." << std::endl;
    }
}

void InterestScheduler::run() {
    while (running) {
        // Sleep for the defined interval
        for(int i = 0; i < intervalSeconds && running; i++) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        
        if (running) {
            std::cout << "\n[SCHEDULER] Executing batch interest application (" 
                      << interestRate << "%)..." << std::endl;
            bank.applyMonthlyInterest(interestRate);
        }
    }
}