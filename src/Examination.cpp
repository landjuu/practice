#include "../models/Examination.h"

Examination::Examination() {
    examOk = false;
    Exam e1 = {"Blood tests", false};
    Exam e2 = {"ECG", false};
    Exam e3 = {"Ultrasound", false};
    exams.push_back(e1);
    exams.push_back(e2);
    exams.push_back(e3);
}

bool Examination::allDone() const {
    for (size_t i = 0; i < exams.size(); i++) {
        if (!exams[i].done) return false;
    }
    return true;
}

void Examination::run() {
    for (size_t i = 0; i < exams.size(); i++) {
        exams[i].done = askYes("Examination completed '" + exams[i].name + "'? ");
    }
    if (allDone()) {
        examOk = askYes("Are the results acceptable for the operation? ");
    }
}

std::string Examination::check() const {
    if (!allDone()) return "not all mandatory examinations have been performed";
    if (!examOk) return "examination results not confirmed by a doctor";
    return "";
}
