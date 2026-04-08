#include "Logger.h"
#include <fstream>
#include <thread>

Logger::Logger() : stopFlag(false) {
    worker = std::thread(&Logger::processLogs, this);
}

Logger::~Logger() {
    {
        std::lock_guard<std::mutex> lock(mtx);
        stopFlag = true;
    }
    cv.notify_all();
    worker.join();
}

void Logger::log(const std::string& message) {
    {
        std::lock_guard<std::mutex> lock(mtx);
        logQueue.push(message);
    }
    cv.notify_one();
}

void Logger::processLogs() {
    std::ofstream file("bank_logs.txt", std::ios::app);

    while (true) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [&]() { return !logQueue.empty() || stopFlag; });

        while (!logQueue.empty()) {
            file << logQueue.front() << std::endl;
            file.flush();
            logQueue.pop();
        }

        if (stopFlag) break;
    }

    file.close();
}