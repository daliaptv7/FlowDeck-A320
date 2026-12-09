//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#include "VerbalCallout.h"

VerbalCallout::VerbalCallout(const std::string& newChallenge, const std::string& newAwaitingAnswer, Role newRole)
        : ProcedureStep(newChallenge, newAwaitingAnswer, newRole)
{
}

bool VerbalCallout::evaluate(const std::string& response, const Cockpit&) const
{
    return response == awaitingAnswer;
}

std::string VerbalCallout::hint() const
{
    return "Say: " + awaitingAnswer;
}

std::unique_ptr<ProcedureStep> VerbalCallout::clone() const
{
    return std::make_unique<VerbalCallout>(*this);
}