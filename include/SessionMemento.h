//
// Created by Dalia-Teodora Petrovici on 12/12/2026.
//

#ifndef OOP_SESSIONMEMENTO_H
#define OOP_SESSIONMEMENTO_H

#include "Cockpit.h"
#include "Flow.h"

class SessionMemento
{
private:
    Cockpit cockpit;
    Flow flow;

    SessionMemento(const Cockpit& newCockpit, const Flow& newFlow);

    friend class TrainingSession;
};

#endif //OOP_SESSIONMEMENTO_H
