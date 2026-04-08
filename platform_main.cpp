#include <iostream>
#include <thread>
#include <vector>
#include <mutex>

#include "banking_core/services/BankService.h"
#include "integration_layer/BankingOrchestrator.h"
#include "fraud_module/FraudAnalyzer.h"
#include "analytics_module/TransactionAnalytics.h"
#include "notification_module/NotificationService.h"
#include "audit_module/AuditLogger.h"
#include "risk_engine_module/RiskEngine.h"
#include "banking_core/utils/Logger.h"

using namespace std;

int main()
{
    Logger logger;
    BankService bank;

    FraudAnalyzer fraud;
    TransactionAnalytics analytics;
    NotificationService notify;
    AuditLogger audit;
    RiskEngine risk;

    BankingOrchestrator orchestrator;

    int acc1 = bank.createAccount(1);
    int acc2 = bank.createAccount(2);

    bank.deposit(acc1, 250000);

    cout << "=== SECURE TRANSFER DEMO ===\n";

    mutex mtx; // ✅ FIX

    auto runTransfer = [&](int from, int to, double amt)
    {
        lock_guard<mutex> lock(mtx);
        orchestrator.executeSecureTransfer(
            bank, fraud, analytics, notify, audit, risk,
            from, to, amt
        );
    };

    thread t1(runTransfer, acc1, acc2, 10000);
    thread t2(runTransfer, acc2, acc1, 8000);

    t1.join();
    t2.join();

    cout << "Total Transfers: " << analytics.totalTransfers() << endl;

    return 0;
}