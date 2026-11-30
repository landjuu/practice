#ifndef PRACTICE_EXTRACT_H
#define PRACTICE_EXTRACT_H
#include "Person.h"

class Extract : public Stage {
public:
    bool dischargeSigned;

    Extract();
    void run();
    std::string check() const;
};

#endif //PRACTICE_EXTRACT_H
