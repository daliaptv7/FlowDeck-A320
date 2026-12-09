//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#include "SwitchCheck.h"

SwitchCheck::SwitchCheck(const std::string& newChallenge, const std::string& newAwaitingAnswer, Role newRole,
                         const std::string& newIdContor, bool newWaitingState)
        : ProcedureStep(newChallenge, newAwaitingAnswer, newRole), idContor(newIdContor), waitingState(newWaitingState)
{
}

// constructor de copiere: baza copiază partea ei din other, noi pe a noastră
SwitchCheck::SwitchCheck(const SwitchCheck& other)
        : ProcedureStep(other), idContor(other.idContor), waitingState(other.waitingState)
{
}

SwitchCheck& SwitchCheck::operator=(const SwitchCheck& other)
{
    if (this != &other)
    {
        ProcedureStep::operator=(other);
        idContor = other.idContor;
        waitingState = other.waitingState;
    }
    return *this;
}

bool SwitchCheck::evaluate(const std::string& response, const Cockpit& cockpit) const
{
    return response == awaitingAnswer && cockpit.isControlOn(idContor) == waitingState;

}

std::string SwitchCheck::hint() const
{
    return "Check control " + idContor + " is " + (waitingState ? "ON" : "OFF") + ", then say: " + awaitingAnswer;
}

std::unique_ptr<ProcedureStep> SwitchCheck::clone() const
{
    return std::make_unique<SwitchCheck>(*this);
}