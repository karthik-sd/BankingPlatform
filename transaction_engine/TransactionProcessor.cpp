#include "TransactionProcessor.h"

bool TransactionProcessor::validateTransaction(int from, int to, double amount)
{
    return from != to && amount > 0;
}

bool TransactionProcessor::processTransfer(BankService &bank, int from, int to, double amount)
{

    if (!validateTransaction(from, to, amount))
        return false;

    Account *fromAcc = bank.getAccountPtr(from);
    Account *toAcc = bank.getAccountPtr(to);

    if (!fromAcc || !toAcc)
        return false;

    return fromAcc->safeTransferTo(*toAcc, amount);
}