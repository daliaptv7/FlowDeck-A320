//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#ifndef OOP_FLOWSTEP_H
#define OOP_FLOWSTEP_H

#include <iosfwd>
#include <string>

#include "Role.h"

// Un pas dintr-un flow: ce control trebuie pus in ce stare si de cine.
class FlowStep
{
private:
    std::string controlId;
    bool expectedState;
    Role role;
    std::string description;

public:
    FlowStep(const std::string& newControlId, bool newExpectedState, Role newRole, const std::string& newDescription);

    const std::string& getControlId() const;
    bool getExpectedState() const;
    Role getRole() const;

    bool matches(const std::string& actionControlId, bool actionState) const;

    friend std::ostream& operator<<(std::ostream& os, const FlowStep& step);
};

#endif //OOP_FLOWSTEP_H
