//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#ifndef OOP_FLOW_H
#define OOP_FLOW_H

#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

#include "FlowStep.h"
#include "Role.h"

enum class StepResult
{
    Correct,
    WrongRole,
    OutOfOrder,
    WrongAction,
    FlowComplete
};

class Flow
{
private:
    std::string name;
    std::vector<FlowStep> steps;
    std::size_t currentIndex = 0;

    const FlowStep* findLaterStep(const std::string& controlId, bool state) const;

public:
    explicit Flow(const std::string& newName);

    static Flow fromStream(std::istream& is);

    void addStep(const FlowStep& step);
    StepResult validateAction(const std::string& controlId, bool state, Role actor);

    const FlowStep* expectedStep() const;
    bool isComplete() const;
    std::size_t completedSteps() const;
    std::size_t totalSteps() const;

    friend std::ostream& operator<<(std::ostream& os, const Flow& flow);
};

#endif //OOP_FLOW_H