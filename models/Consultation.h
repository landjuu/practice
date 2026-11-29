#ifndef PRACTICE_CONSULTATION_H
#define PRACTICE_CONSULTATION_H
#include "Person.h"
class Consultation : public Stage {
public:
    std::string complaints;
    std::string diagnosis;
    bool surgeryIndicated;

    Consultation();
    void run();
    std::string check() const;
};

#endif //PRACTICE_CONSULTATION_H
