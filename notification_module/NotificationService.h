#ifndef NOTIFICATION_SERVICE_H
#define NOTIFICATION_SERVICE_H

#include <string>

class NotificationService
{
public:
    void sendNotification(const std::string& msg);
    void sendAlert(const std::string& msg);
    void sendFraudAlert(int accNo);
    void sendBalanceAlert(int accNo, double balance);
};

#endif