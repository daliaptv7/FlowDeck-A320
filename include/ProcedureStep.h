//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#ifndef OOP_PROCEDURESTEP_H
#define OOP_PROCEDURESTEP_H

#include <iosfwd>
#include <memory>
#include <string>

#include "Cockpit.h"
#include "Role.h"

class ProcedureStep
{
protected:
    std::string challenge;
    std::string awaitingAnswer;
    Role role;

public:
    ProcedureStep(const std::string& newChallenge, const std::string& newAwaitingAnswer, Role newRole);

    virtual ~ProcedureStep();

    virtual bool evaluate(const std::string& response, const Cockpit& cockpit) const = 0;
    virtual std::string hint() const = 0;

    virtual std::unique_ptr<ProcedureStep> clone() const = 0;
    virtual std::string expectedResponse() const;

    const std::string& getChallenge() const;
    Role getRole() const;

    friend std::ostream& operator<<(std::ostream& os, const ProcedureStep& step);
};

#endif //OOP_PROCEDURESTEP_H