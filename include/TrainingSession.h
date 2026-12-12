//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#ifndef OOP_TRAININGSESSION_H
#define OOP_TRAININGSESSION_H

#include <cstddef>
#include <iosfwd>
#include <string>

#include "Checklist.h"
#include "Cockpit.h"
#include "Flow.h"
#include "Role.h"
#include "History.h"
#include "SessionMemento.h"

class TrainingSession
{
private:
    Cockpit cockpit;
    Flow flow;
    Checklist checklist;
    Role userRole;
    std::size_t correctActions = 0;
    std::size_t wrongOrder = 0;
    std::size_t wrongRole = 0;
    std::size_t wrongActions = 0;
    std::size_t checklistMistakes = 0;
    std::size_t hintsUsed = 0;
    std::size_t sessionId;
    History<SessionMemento> history;
    History<std::string> actionLog;
    static std::size_t nextSessionId;

    void runCopilotSteps(std::ostream& out);
    std::size_t totalMistakes() const;
    SessionMemento createMemento() const;
    void restore(const SessionMemento& memento);

public:
    TrainingSession(const Cockpit& newCockpit, const Flow& newFlow, Role newUserRole, const Checklist& newChecklist);

    void start(std::ostream& out);
    void printInstructions(std::ostream& out) const;
    void hint(std::ostream& out);
    StepResult processAction(const std::string& controlId, bool state, std::ostream& out);
    bool answerChecklist(const std::string& response, std::ostream& out);
    bool isFinished() const;
    void generateReport(std::ostream& out) const;

    const Cockpit& getCockpit() const;
    const Flow& getFlow() const;
    const Checklist& getChecklist() const;

    bool undo(std::ostream& out);
    std::size_t undoAvailable() const;
    void printLog(std::ostream& out) const;

    static std::size_t getSessionsStarted();

    friend std::ostream& operator<<(std::ostream& os, const TrainingSession& session);
};

#endif //OOP_TRAININGSESSION_H
