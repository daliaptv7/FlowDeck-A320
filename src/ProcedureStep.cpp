//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//
#include "ProcedureStep.h"

#include <iostream>

ProcedureStep::ProcedureStep(const std::string& newChallenge, const std::string& newAwaitingAnswer, Role newRole)
    : challenge(newChallenge), awaitingAnswer(newAwaitingAnswer), role(newRole)
{
}

ProcedureStep::~ProcedureStep()
{
}

const std::string& ProcedureStep::getChallenge() const
{
    return challenge;
}

Role ProcedureStep::getRole() const
{
    return role;
}

std::string ProcedureStep::expectedResponse() const
{
    return awaitingAnswer;
}

std::ostream& operator<<(std::ostream& os, const ProcedureStep& step)
{
    os << toString(step.role) << ": " << step.challenge << " ... " << step.awaitingAnswer;
    return os;
}