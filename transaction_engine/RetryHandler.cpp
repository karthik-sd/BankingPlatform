#include "RetryHandler.h"

bool RetryHandler::shouldRetry(int attempts) {
    return attempts < 3;
}