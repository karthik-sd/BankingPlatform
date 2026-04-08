#include "MLScoreSimulator.h"

double MLScoreSimulator::predictRisk(double amount) {
    if (amount > 50000) return 85;
    return 30;
}