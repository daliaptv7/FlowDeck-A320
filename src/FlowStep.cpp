//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#include "FlowStep.h"

#include <iostream>

FlowStep::FlowStep(const std::string& newControlId, bool newExpectedState, Role newRole, const std::string& newDescription)
    : controlId(newControlId), expectedState(newExpectedState), role(newRole), description(newDescription)
{

}

const std::string& FlowStep::getControlId() const
{
    return controlId;
}

bool FlowStep::getExpectedState() const
{
    return expectedState;
}

Role FlowStep::getRole() const
{
    return role;
}

bool FlowStep::matches(const std::string& actionControlId, bool actionState) const
{
    return controlId == actionControlId && expectedState == actionState;
}

std::ostream& operator<<(std::ostream& os, const FlowStep& step)
{
    os << toString(step.role) << ": " << step.controlId << " -> " << (step.expectedState ? "ON" : "OFF")
       << " (" << step.description << ")";
    return os;
}