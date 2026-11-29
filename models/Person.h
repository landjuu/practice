//
// Created by User on 29.11.2026.
//

#ifndef PRACTICE_PERSON_H
#define PRACTICE_PERSON_H
#include <cstdint>
#include <string>
#include <iostream>
#include <vector>

std::string ask(std::string question);
int32_t askInt32(std::string question);
int64_t askInt64(std::string question);
bool askYes(std::string question);

class Stage {
public:
    virtual ~Stage() {}

    virtual void run() = 0;

    virtual std::string check() const = 0;
};

class Schedule {
private:
    std::vector<int> busy;
public:
    bool isFree(int slot) const;
    void book(int slot);
    void release(int slot);
};

class Person {
protected:
    int32_t id;
    std::string name;
public:
    Person(int32_t id, std::string name);
    virtual ~Person();
    int32_t getId() const;
    std::string getName() const;
    virtual std::string getRole() const = 0;
};

class Patient : public Person {
private:
    int32_t age;
public:
    Patient(int32_t id, std::string name, int32_t age);
    int32_t getAge() const;
    std::string getRole() const;
};

class Doctor : public Person {
protected:
    Schedule schedule;
public:
    Doctor(int32_t id, std::string name);
    Schedule& getSchedule();
};

class Surgeon : public Doctor {
public:
    Surgeon(int32_t id, std::string name);
    std::string getRole() const;
};

class Anesthesiologist : public Doctor {
public:
    Anesthesiologist(int32_t id, std::string name);
    std::string getRole() const;
};

#endif //PRACTICE_PERSON_H
