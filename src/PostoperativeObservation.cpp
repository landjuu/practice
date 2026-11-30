#include "../models/PostoperativeObservation.h"

PostoperativeObservation::PostoperativeObservation() {
    complication = false;
}

bool PostoperativeObservation::vitalsStable() const {
    if (vitals.size() < 2) return false;
    VitalRecords v = vitals[vitals.size() - 1];
    if (v.pulse < 55 || v.pulse > 100) return false;
    if (v.pressure < 100 || v.pressure > 140) return false;
    if (v.temperature >= 37.8) return false;
    return true;
}

void PostoperativeObservation::run() {
    VitalRecords v;
    v.pulse = askInt32("Pulse: ");
    v.pressure = askInt32("Systolic pressure: ");
    v.temperature = askDouble("Temperature: ");
    vitals.push_back(v);
    complication = askYes("Are there any complications?");
}

std::string PostoperativeObservation::check() const {
    if (complication) return "";
    if (!vitalsStable()) return "readings are unstable, or there are fewer than two measurements";
    return "";
}
