#ifndef PRACTICE_POSTOPERATIVEOBSERVATION_H
#define PRACTICE_POSTOPERATIVEOBSERVATION_H
#include "Person.h"

struct VitalRecords {
    int32_t pulse;
    int32_t pressure;
    double temperature;
};

class PostoperativeObservation : public Stage {
public:
    std::vector<VitalRecords> vitals;
    bool complication;

    PostoperativeObservation();
    bool vitalsStable() const;
    void run();
    std::string check() const;
};

#endif //PRACTICE_POSTOPERATIVEOBSERVATION_H
