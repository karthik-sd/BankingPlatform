#include "AuditLogger.h"
#include <vector>

void AuditLogger::logEvent(const std::string& event)
{
    auditTrail.push_back(event);
}

void AuditLogger::logTransfer(int from,int to,double amount)
{
    auditTrail.push_back(
        "TRANSFER: " + std::to_string(from) + " -> " +
        std::to_string(to) + " : " + std::to_string(amount)
    );
}

void AuditLogger::logFailure(const std::string& reason)
{
    auditTrail.push_back("FAILURE: " + reason);
}

std::vector<std::string> AuditLogger::getAuditTrail()
{
    return auditTrail;
}

int AuditLogger::totalEvents()
{
    return auditTrail.size();
}

std::vector<std::string> AuditLogger::searchLogs(const std::string& keyword)
{
    std::vector<std::string> result;

    for(const auto& log : auditTrail)
    {
        if(log.find(keyword) != std::string::npos)
            result.push_back(log);
    }

    return result;
}