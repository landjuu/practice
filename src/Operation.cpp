#include "../models/Operation.h"
#include <iostream>

OperatingRoom::OperatingRoom(std::string name) {
    this->name = name;
}

std::string OperatingRoom::getName() const { return name; }

Schedule& OperatingRoom::getSchedule() { return schedule; }

Resources::Resources() {
    surgeons.push_back(Surgeon(1, "Shkarpetkin"));
    surgeons.push_back(Surgeon(2, "Vasyko"));
    anesthesiologists.push_back(Anesthesiologist(3, "Kovalenko"));
    rooms.push_back(OperatingRoom("Operating Room No. 1"));
    rooms.push_back(OperatingRoom("Operating Room No. 2"));
}

Preparation::Preparation(Resources* resources) {
    this->resources = resources;
    consent = false;
    anesthesiaOk = false;
    checklistDone = false;
    surgeon = nullptr;
    anesthesiologist = nullptr;
    room = nullptr;
    slot = -1;
}

bool Preparation::bookResources(int32_t newSlot) {
    Surgeon* s = nullptr;
    Anesthesiologist* a = nullptr;
    OperatingRoom* r = nullptr;

    for (size_t i = 0; i < resources->surgeons.size(); i++) {
        if (resources->surgeons[i].getSchedule().isFree(newSlot)) {
            s = &resources->surgeons[i];
            break;
        }
    }
    for (size_t i =0; i < resources->anesthesiologists.size(); i++) {
        if (resources->anesthesiologists[i].getSchedule().isFree(newSlot)) {
            a = &resources->anesthesiologists[i];
            break;
        }
    }
    for (size_t i = 0; i < resources->rooms.size(); i++) {
        if (resources->rooms[i].getSchedule().isFree(newSlot)) {
            r = &resources->rooms[i];
            break;
        }
    }

    if (s == nullptr || a == nullptr || r == nullptr) { return false; }

    s->getSchedule().book(newSlot);
    a->getSchedule().book(newSlot);
    r->getSchedule().book(newSlot);
    surgeon = s;
    anesthesiologist = a;
    room = r;
    slot = newSlot;
    return true;
}

void Preparation::releaseResources() {
    if (slot < 0) { return; }
    surgeon->getSchedule().release(slot);
    anesthesiologist->getSchedule().release(slot);
    room->getSchedule().release(slot);
    surgeon = nullptr;
    anesthesiologist = nullptr;
    room = nullptr;
    slot = -1;
}

void Preparation::run() {
    consent = askYes("Is the patient's consent signed?");
    anesthesiaOk = askYes("Is there an anesthesiologist's report?");
    checklistDone = askYes("Has the preparation checklist been completed?");

    if (slot < 0) {
        int32_t newSlot = askInt32("Time of operation (hour, 0–23): ");
        if (newSlot < 0 || newSlot > 23) {
            std::cout << "Invalid hour: enter a number from 0 to 23" << newSlot << std::endl;
        } else if (bookResources(newSlot)) {
            std::cout << "Reserved: surgeon " << surgeon->getName() << ", " << room->getName() << std::endl;
        } else {
            std::cout << "At the moment, there is no available surgeon, anesthesiologist, or operating room" << std::endl;
        }
    }
}

std::string Preparation::check() const {
    if (!consent) { return "no signed patient consent"; }
    if (!anesthesiologist) { return "no anesthesiologist's assessment"; }
    if (!checklistDone) { return "preparation checklist not completed"; }
    if (slot <0) { return "the surgeon, anesthesiologist, and operating room have not been booked"; }
    return "";
}

Operation::Operation() {
    operationDone = false;
}

void Operation::run() {
    std::cout << "The operation is performed: " << roomName << ", surgeon" << surgeonName << std::endl;
    operationDone = true;
}

std::string Operation::check() const {
    if (!operationDone) { return "The operation has not yet been performed."; }
    return "";
}