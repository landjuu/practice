#include "../models/Menu.h"

MedicalCase::MedicalCase(int32_t id, Patient patient, int32_t urgency, Resources* resources)
    : patient(patient), preparation(resources) {
    this->id = id;
    this->urgency = urgency;
    stage = CONSULTATION;
    finished = false;
}

bool MedicalCase::isActive() const {
    return !finished && stage != STOPPED;
}

Stage* MedicalCase::currentStage() {
    if (stage == CONSULTATION) return &consultation;
    if (stage == EXAMINATION) return &examination;
    if (stage == PREPARATION) return &preparation;
    if (stage == OPERATION) return &operation;
    if (stage == POSTOP) return &postop;
    return &extract;
}

void MedicalCase::moveTo(int32_t newStage) {
    history.push(stage);
    stage = newStage;

    if (newStage == OPERATION) {
        operation.surgeonName = preparation.surgeon->getName();
        operation.roomName = preparation.room->getName();
    }
}

void MedicalCase::stop(std::string reason) {
    stopReason = reason;
    moveTo(STOPPED);
    preparation.releaseResources();
}

std::string MedicalCase::advance() {
    std::string reason = currentStage()->check();
    if (reason != "") {
        return "Cannot continue: " + reason;
    }

    if (stage == CONSULTATION && !consultation.surgeryIndicated) {
        stop("there are no indications for surgery");
        return "The process has stopped: there are no indications for surgery";
    }

    if (stage == POSTOP && postop.complication) {
        postop.complication = false;
        operation.operationDone = false;
        moveTo(OPERATION);
        return "Complication: return to the 'Performing the operation' stage";
    }

    if (stage == EXTRACT) {
        finished = true;
        preparation.releaseResources();
        return "The patient has been discharged, the case is closed";
    }

    moveTo(stage + 1);
    return "Proceed to stage: " + STAGE_NAMES[stage];
}

void Menu::printMenu() {
    std::cout << std::endl << "=== Patient admission and surgery ===" << std::endl;
    std::cout << "1. New Case" << std::endl;
    std::cout << "2. Complete the current stage and proceed" << std::endl;
    std::cout << "3. To-do list (by urgency)" << std::endl;
    std::cout << "4. Search by Full Name" << std::endl;
    std::cout << "5. Statistics by stage" << std::endl;
    std::cout << "6. Case Transfer History" << std::endl;
    std::cout << "7. Halt the case proceedings" << std::endl;
    std::cout << "0. Out" << std::endl;
}

void Menu::printCase(const MedicalCase& c) {
    std::cout << "#" << c.id << " " << c.patient.getName()
        << " | " << URGENCY_NAMES[c.urgency]
        << " | " << STAGE_NAMES[c.stage];
    if (c.finished) std::cout << " (completed)";
    if (c.stage == STOPPED) std::cout << " (" << c.stopReason << ")";
    std::cout << std::endl;
}

MedicalCase* Menu::findCase(int32_t id) {
    for (size_t i = 0; i < cases.size(); i++) {
        if (cases[i].id == id) return &cases[i];
    }
    return nullptr;
}

void Menu::newCase() {
    std::string name = ask("Patient's Full Name: ");
    int32_t age = askInt32("Age: ");
    int32_t urgency = askInt32("Urgency (0 planned, 1 urgent, 2 emergency): ");

    if (name == "" || age <= 0 || urgency < 0 || urgency > 2) {
        std::cout << "incorrect data" << std::endl;
        return;
    };
    int32_t id = static_cast<int32_t>(cases.size()) + 1;
    cases.push_back(MedicalCase(id, Patient(id, name, age), urgency, &resources));
    std::cout << " Case created #" << id << std::endl;
}

void Menu::runStage() {
    MedicalCase* c = findCase(askInt32("case number: "));
    if (c == nullptr) {
        std::cout << "Case not found" << std::endl;
        return;
    }
    if (!c->isActive()) {
        std::cout << "The case is already closed or suspended" << std::endl;
        return;
    }
    std::cout << "Stage: " << STAGE_NAMES[c->stage] << std::endl;
    c->currentStage()->run();
    std::cout << c->advance() << std::endl;
}

void Menu::showCases() {
    std::vector<MedicalCase*> list;
    for (size_t i = 0; i < cases.size(); i++) {
        list.push_back(&cases[i]);
    }
    for (size_t i = 0; i < list.size(); i++) {
        for (size_t j = 0; j + 1 < list.size() - i; j++) {
            if (list[j]->urgency < list[j + 1]->urgency) {
                MedicalCase* temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
    for (size_t i = 0; i < list.size(); i++) {
        printCase(*list[i]);
    }
}

void Menu::searchCases() {
    std::string part = ask("Part of full name: ");
    bool found = false;
    for (size_t i = 0; i < cases.size(); i++) {
        if (cases[i].patient.getName().find(part) != std::string::npos) {
            printCase(cases[i]);
            found = true;
        }
    }
    if (!found) std::cout << "Nothing found" << std::endl;
}

void Menu::showStats() {
    for (int32_t s = 0; s <= STOPPED; s++) {
        int32_t count = 0;
        for (size_t i = 0; i < cases.size(); i++) {
            if (cases[i].stage == s) count++;
        }
        std::cout << STAGE_NAMES[s] << ": " << count << std::endl;
    }
}

void Menu::showHistory() {
    MedicalCase* c = findCase(askInt32("case number: "));
    if (c == nullptr) {
        std::cout << "Case not found" << std::endl;
        return;
    }
    std::stack<int32_t> copy = c->history;
    while (!copy.empty()) {
        std::cout << STAGE_NAMES[copy.top()] << std::endl;
        copy.pop();
    }
    std::cout << "now: " << STAGE_NAMES[c->stage] << std::endl;
}

void Menu::stopCase() {
    MedicalCase* c = findCase(askInt32("case number: "));
    if (c == nullptr) {
        std::cout << "Case not found" << std::endl;
        return;
    }
    c->stop(ask("Reason for the stop: "));
}

void Menu::run() {
    int choice = -1;
    while (choice != 0) {
        printMenu();
        choice = askInt32("> ");
        if (choice == 1) newCase();
        else if (choice == 2) runStage();
        else if (choice == 3) showCases();
        else if (choice == 4) searchCases();
        else if (choice == 5) showStats();
        else if (choice == 6) showHistory();
        else if (choice == 7) stopCase();
        else if (choice != 0) std::cout << "invalid menu item" << std::endl;
    }
}
