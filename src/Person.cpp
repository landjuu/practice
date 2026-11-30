#include "../models/Person.h"
#include <cstdlib>
#include <iostream>

std::string ask(std::string question) {
    std::cout << question;
    std::string line;
    if (!getline(std::cin,line)) {
        exit(0);
    }
    return line;
}


int32_t askInt32(std::string question) {
    while (true) {
        std::string line = ask(question);
        try {
            return std::stoi(line);
        } catch (...) {
            std::cout << "Enter a number" << std::endl;
        }
    }
}

double askDouble(std::string question) {
    while (true) {
        std::string line = ask(question);
        try {
            return std::stoi(line);
        } catch (...) {
            std::cout << "Enter a number" << std::endl;
        }
    }
}

int64_t askInt64(std::string question) {
    while (true) {
        std::string line = ask(question);
        try {
            return std::stoll(line);
        } catch (...) {
            std::cout << "Enter a number" << std::endl;
        }
    }
}

bool askYes(std::string question) {
    std::string line = ask(question + "Yes/No: ");
    return line == "yes" || line == "Yes";
}

bool Schedule::isFree(int slot) const {
    for (size_t i = 0; i < busy.size(); i++) {
        if (busy[i] == slot) return false;
    }
    return true;
}

void Schedule::book(int slot) {
    busy.push_back(slot);
}

void Schedule::release(int slot) {
    for (size_t i = 0; i < busy.size(); i++) {
        if (busy[i] == slot) {
            busy.erase(busy.begin() + i);
            return;
        }
    }
}

Person::Person(int32_t id, std::string name) {
    this->id = id;
    this->name = name;
}

Person::~Person() {}

int32_t Person::getId() const { return id; }

std::string Person::getName() const { return name; }

Patient::Patient(int32_t id, std::string name, int32_t age) : Person(id, name) {
    this->age = age;
}

int32_t Patient::getAge() const { return age; }

std::string Patient::getRole() const { return "Patient"; }

Doctor::Doctor(int32_t id, std::string name) : Person(id, name) {}

Schedule& Doctor::getSchedule() { return schedule; }

Surgeon::Surgeon(int32_t id, std::string name) : Doctor(id, name) {}

std::string Surgeon::getRole() const { return "Surgeon"; }

Anesthesiologist::Anesthesiologist(int32_t id, std::string name) : Doctor(id, name) {}

std::string Anesthesiologist::getRole() const { return "Anesthesiologist"; }
