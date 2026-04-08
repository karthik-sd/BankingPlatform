#include "NotificationService.h"
#include <iostream>

void NotificationService::sendNotification(const std::string& msg)
{
    std::cout<<"[NOTIFICATION] "<<msg<<std::endl;
}

void NotificationService::sendAlert(const std::string& msg)
{
    std::cout<<"[ALERT] "<<msg<<std::endl;
}

void NotificationService::sendFraudAlert(int accNo)
{
    std::cout<<"[FRAUD ALERT] Account "<<accNo<<" flagged!"<<std::endl;
}

void NotificationService::sendBalanceAlert(int accNo,double balance)
{
    std::cout<<"[BALANCE ALERT] Acc "<<accNo<<" balance: "<<balance<<std::endl;
}