//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#ifndef OOP_CHECKLIST_H
#define OOP_CHECKLIST_H

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "Cockpit.h"
#include "ProcedureStep.h"

class Checklist
{
private:
    std::string name;
    std::vector<std::unique_ptr<ProcedureStep>> items;
    std::size_t currentIndex = 0;

public:
    explicit Checklist(const std::string& newName);

    Checklist(const Checklist& checklist);
    Checklist& operator=(const Checklist& checklist);

    void addItem(std::unique_ptr<ProcedureStep> item);

    const ProcedureStep* currentItem() const;
    bool answerCurrent(const std::string& response, const Cockpit& cockpit);
    bool isComplete() const;

    std::size_t countCockpitChecks() const;

    friend std::ostream& operator<<(std::ostream& os, const Checklist& checklist);
};

#endif //OOP_CHECKLIST_H
