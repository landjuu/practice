#include "../models/Consultation.h"

Consultation::Consultation() {
    surgeryIndicated = false;
}

void Consultation::run() {
    std::string complaints = ask("Patient's complaints: ");
    std::string diagnosis = ask("Preliminary diagnosis: ");
    surgeryIndicated = askYes("Is surgery indicated?: ");
}

std::string Consultation::check() const {
    if (complaints == "" || diagnosis == "") {
        return "no complaint or diagnosis recorded";
    }
    return "";
}
