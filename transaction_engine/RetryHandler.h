#ifndef RETRY_HANDLER_H
#define RETRY_HANDLER_H

class RetryHandler {
public:
    bool shouldRetry(int attempts);
};

#endif