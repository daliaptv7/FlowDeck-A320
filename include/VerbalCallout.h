//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#ifndef OOP_VERBALCALLOUT_H
#define OOP_VERBALCALLOUT_H

#include "ProcedureStep.h"

class VerbalCallout : public ProcedureStep
{
    public:
    VerbalCallout(const std::string& newChallenge, const std::string& newAwaitingAnswer, Role newRole);

    bool evaluate(const std::string& response, const Cockpit& cockpit) const override;
    std::string hint() const override;

    std::unique_ptr<ProcedureStep> clone() const override;
};

#endif //OOP_VERBALCALLOUT_H
