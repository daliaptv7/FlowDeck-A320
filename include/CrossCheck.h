//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#ifndef OOP_CROSSCHECK_H
#define OOP_CROSSCHECK_H
#include "ProcedureStep.h"

class CrossCheck : public ProcedureStep
{
public:
    CrossCheck(const std::string& newChallenge, const std::string& newAwaitingAnswer, Role newRole);

    bool evaluate(const std::string& response, const Cockpit& cockpit) const override;
    std::string hint() const override;

    std::unique_ptr<ProcedureStep> clone() const override;
    std::string expectedResponse() const override;
};
#endif //OOP_CROSSCHECK_H
