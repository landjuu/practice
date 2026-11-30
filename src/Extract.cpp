#include "../models/Extract.h"

Extract::Extract() {
    dischargeSigned = false;
}

void Extract::run() {
    dischargeSigned = askYes("Did the doctor sign the discharge papers?");
}

std::string Extract::check() const {
    if (!dischargeSigned) {
        return  "The discharge summary is not signed by a doctor.";
    }
    return "";
}
