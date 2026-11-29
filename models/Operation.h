#ifndef PRACTICE_OPERATION_H
#define PRACTICE_OPERATION_H
#include "Person.h"
#include <vector>

class OperatingRoom {
private:
    std::string name;
    Schedule schedule;
public:
    OperatingRoom(std::string name);
    std::string getName() const;
    Schedule& getSchedule();
};

struct Resources {
    std::vector<Surgeon> surgeons;
    std::vector<Anesthesiologist> anesthesiologists;
    std::vector<OperatingRoom> rooms;

    Resources();
};

class Preparation : public Stage {
private:
    Resources* resources;
public:
    bool consent;
    bool anesthesiaOk;
    bool checklistDone;
    Surgeon* surgeon;
    Anesthesiologist* anesthesiologist;
    OperatingRoom* room;
    int32_t slot;

    Preparation(Resources* resources);
    bool bookResources(int32_t newSlot);
    void releaseResources();
    void run();
    std::string check() const;
};

class Operation : public Stage {
public:
    bool operationDone;
    std::string surgeonName;
    std::string roomName;

    Operation();
    void run();
    std::string check() const;
};

#endif //PRACTICE_OPERATION_H
