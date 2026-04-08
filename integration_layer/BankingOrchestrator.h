#include "BankingOrchestrator.h"
#include "../fraud_module/MLScoreSimulator.h"

bool BankingOrchestrator::executeSecureTransfer(
    BankService &bank,
    FraudAnalyzer &fraud,
    TransactionAnalytics &analytics,
    NotificationService &notify,
    AuditLogger &audit,
    RiskEngine &risk,
    int from,
    int to,
    double amount)
{
    if (amount <= 0)
    {
        audit.logFailure("Invalid amount");
        return false;
    }

    if (!bank.accountExists(from) || !bank.accountExists(to))
    {
        audit.logFailure("Account not found");
        return false;
    }

    // Rate limiting
    if (bank.isRateLimited(from))
    {
        notify.sendAlert("Rate limit exceeded");
        audit.logFailure("Too many transactions");
        return false;
    }

    // Fraud anomaly
    if (fraud.detectAnomaly(from, amount))
    {
        notify.sendFraudAlert(from);
        audit.logFailure("Fraud detected");
        return false;
    }

    // Risk + ML
    double riskVal = risk.calculateRiskScore(amount, analytics.totalTransfers());
    double fraudScore = fraud.riskScore(from, amount);

    MLScoreSimulator ml;
    double mlScore = ml.predictRisk(amount);

    // ✅ FIX: unified decision logic
    if (mlScore > 80 || risk.isHighRisk(riskVal) || fraudScore > 80)
    {
        bank.freezeAccount(from);
        notify.sendFraudAlert(from);
        audit.logFailure("Blocked high risk");
        return false;
    }

    // Transfer
    if (!bank.transfer(from, to, amount))
    {
        audit.logFailure("Transfer failed");
        return false;
    }

    analytics.recordTransfer(from, to, amount);

    if (fraud.detectPattern(from))
        notify.sendAlert("Pattern detected");

    auto bal = bank.getAccountBalance(from);
    if (bal.has_value())
        notify.sendBalanceAlert(from, bal.value());

    audit.logTransfer(from, to, amount);

    return true;
}