#include "BehaviorAnalyzer.h"

bool BehaviorAnalyzer::unusualFrequency(int txnCount) {
    return txnCount > 10;
}