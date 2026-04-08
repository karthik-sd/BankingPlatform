#ifndef AUDIT_LOGGER_H
#define AUDIT_LOGGER_H

#include <vector>
#include <string>

class AuditLogger
{
private:
    std::vector<std::string> auditTrail;

public:
    void logEvent(const std::string& event);
    void logTransfer(int from,int to,double amount);
    void logFailure(const std::string& reason);
    std::vector<std::string> getAuditTrail();
    int totalEvents();
    std::vector<std::string> searchLogs(const std::string& keyword);
};

#endif