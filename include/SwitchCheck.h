//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#ifndef OOP_SWITCHCHECK_H
#define OOP_SWITCHCHECK_H

#include "ProcedureStep.h"

class SwitchCheck : public ProcedureStep
{
    private:
        std::string idContor;
        bool waitingState;

    public:
    SwitchCheck(const std::string& newChallenge, const std::string& newAwaitingAnswer, Role newRole, const std::string& newIdContor, bool newWaitingState);


    SwitchCheck(const SwitchCheck& other);
    SwitchCheck& operator=(const SwitchCheck& other);

    bool evaluate(const std::string& response, const Cockpit& cockpit) const override;
    std::string hint() const override;

    std::unique_ptr<ProcedureStep> clone() const override;
};

#endif //OOP_SWITCHCHECK_H
