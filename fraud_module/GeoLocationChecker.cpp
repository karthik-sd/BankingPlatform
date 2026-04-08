#include "GeoLocationChecker.h"

bool GeoLocationChecker::isSuspiciousLocation(int accountId) {
    return accountId % 7 == 0; // dummy logic
}