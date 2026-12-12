//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//
#include "CrossCheck.h"

CrossCheck::CrossCheck(const std::string& newChallenge, const std::string& newAwaitingAnswer, Role newRole)
        : ProcedureStep(newChallenge, newAwaitingAnswer, newRole)
{
}

bool CrossCheck::evaluate(const std::string& response, const Cockpit&) const
{
    return response == expectedResponse();
}

std::string CrossCheck::hint() const
{
    return "Both pilots check, then say: " + expectedResponse();
}

std::unique_ptr<ProcedureStep> CrossCheck::clone() const
{
    return std::make_unique<CrossCheck>(*this);
}

std::string CrossCheck::expectedResponse() const
{
    return awaitingAnswer + " CHECKED";
}