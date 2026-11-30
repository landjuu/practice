#include "../models/Consultation.h"

Consultation::Consultation() {
    surgeryIndicated = false;
}

void Consultation::run() {
    complaints = ask("Patient's complaints: ");
    diagnosis = ask("Preliminary diagnosis: ");
    surgeryIndicated = askYes("Is surgery indicated?: ");
}

std::string Consultation::check() const {
    if (complaints == "" || diagnosis == "") {
        return "no complaint or diagnosis recorded";
    }
    return "";
}
