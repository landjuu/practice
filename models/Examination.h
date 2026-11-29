#ifndef PRACTICE_EXAMINATION_H
#define PRACTICE_EXAMINATION_H
#include "Person.h"

struct Exam {
    std::string name;
    bool done;
};

class Examination : public Stage {
public:
    std::vector<Exam> exams;
    bool examOk;

    Examination();
    bool allDone() const;
    void run();
    std::string check() const;
};

#endif //PRACTICE_EXAMINATION_H
