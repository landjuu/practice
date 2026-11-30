#ifndef PRACTICE_MENU_H
#define PRACTICE_MENU_H
#include <stack>
#include <vector>
#include <string>
#include "Person.h"
#include "Consultation.h"
#include "Examination.h"
#include "Extract.h"
#include "PostoperativeObservation.h"
#include "Operation.h"

enum StageId { CONSULTATION, EXAMINATION, PREPARATION, OPERATION, POSTOP, EXTRACT, STOPPED };

const std::string STAGE_NAMES[7] = {
    "Consultation",
    "Examination",
    "Preoperative preparation",
    "Surgery",
    "Postoperative monitoring",
    "Discharge",
    "Process stopped"
};

const std::string URGENCY_NAMES[3] = { "Scheduled", "Urgent", "Emergency" };

class MedicalCase {
public:
    int32_t id;
    Patient patient;
    int32_t stage;
    int32_t urgency;
    bool finished;
    std::string stopReason;
    std::stack<int32_t> history;

    Consultation consultation;
    Examination examination;
    Preparation preparation;
    Operation operation;
    PostoperativeObservation postop;
    Extract extract;

    MedicalCase(int32_t id, Patient patient, int32_t urgency, Resources* resources);
    bool isActive() const;
    Stage* currentStage();
    void moveTo(int32_t newStage);
    void stop(std::string reason);
    std::string advance();
};

class Menu {
private:
    Resources resources;
    std::vector<MedicalCase> cases;

    void printMenu();
    void printCase(const MedicalCase& c);
    MedicalCase* findCase(int32_t id);
    void newCase();
    void runStage();
    void showCases();
    void searchCases();
    void showStats();
    void showHistory();
    void stopCase();
public:
    void run();
};

#endif //PRACTICE_MENU_H
