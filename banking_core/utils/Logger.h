#ifndef LOGGER_H
#define LOGGER_H

#include <queue>
#include <string>
#include <thread>
#include <mutex>
#include <condition_variable>

class Logger {
private:
    std::queue<std::string> logQueue;
    std::mutex mtx;
    std::condition_variable cv;
    bool stopFlag;
    std::thread worker;

    void processLogs();

public:
    Logger();
    ~Logger();

    void log(const std::string& message);
};

#endif