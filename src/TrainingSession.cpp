//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#include "TrainingSession.h"

#include <iostream>

// Definitia atributului static in afara oricarei functii
std::size_t TrainingSession::nextSessionId = 1;

TrainingSession::TrainingSession(const Cockpit& newCockpit, const Flow& newFlow, Role newUserRole,
                                 const Checklist& newChecklist)
    : cockpit(newCockpit), flow(newFlow), checklist(newChecklist), userRole(newUserRole),
                        sessionId(nextSessionId++), cockpitHistory(10), flowHistory(10)
{
}

void TrainingSession::runCopilotSteps(std::ostream& out)
{
    const FlowStep* step = flow.expectedStep();
    while (step != nullptr && step->getRole() != userRole)
    {
        out << "Copilot " << *step << '\n';
        cockpit.performAction(step->getControlId(), step->getExpectedState());
        flow.validateAction(step->getControlId(), step->getExpectedState(), step->getRole());
        step = flow.expectedStep();
    }
}

std::size_t TrainingSession::totalMistakes() const
{
    return wrongOrder + wrongRole + wrongActions + checklistMistakes;
}

void TrainingSession::start(std::ostream& out)
{
    out << "Session started as " << toString(userRole) << ".\n";
    runCopilotSteps(out);
}

/* Proceseaza o actiune a utilizatorului:
   1. o valideaza fata de flow (ordine si rol);
   2. daca e corecta, schimba starea controlului in cockpit si lasa copilotul sa continue;
   3. daca e gresita, cockpitul ramane neschimbat si greseala este inregistrata.*/
StepResult TrainingSession::processAction(const std::string& controlId, bool state, std::ostream& out)
{
    if (!cockpit.hasControl(controlId))
    {
        ++wrongActions;
        out << "Unknown control: " << controlId << '\n';
        return StepResult::WrongAction;
    }

    const Cockpit cockpitBefore = cockpit;
    const Flow flowBefore = flow;

    const StepResult result = flow.validateAction(controlId, state, userRole);
    switch (result)
    {
    case StepResult::Correct:
        cockpitHistory.push(cockpitBefore);
        flowHistory.push(flowBefore);
        ++correctActions;
        cockpit.performAction(controlId, state);
        out << "Correct.\n";
        runCopilotSteps(out);
        break;
    case StepResult::WrongRole:
        ++wrongRole;
        out << "Wrong role: this step belongs to the other pilot.\n";
        break;
    case StepResult::OutOfOrder:
        ++wrongOrder;
        out << "Out of order: this action comes later in the flow.\n";
        break;
    case StepResult::WrongAction:
        ++wrongActions;
        out << "Wrong action: it is not part of the remaining flow.\n";
        break;
    case StepResult::FlowComplete:
        out << "The flow is already complete.\n";
        break;
    }
    return result;
}


bool TrainingSession::answerChecklist(const std::string& response, std::ostream& out)
{
    if (!flow.isComplete())
    {
        out << "Finish the flow first, then run the checklist.\n";
        return false;
    }
    const ProcedureStep* item = checklist.currentItem();
    if (item == nullptr)
    {
        out << "The checklist is already complete.\n";
        return false;
    }
    if (checklist.answerCurrent(response, cockpit))
    {
        ++correctActions;
        out << "Checked.\n";
        return true;
    }
    ++checklistMistakes;
    out << "Not correct. Hint: " << item->hint() << '\n';
    return false;
}

bool TrainingSession::isFinished() const
{
    return flow.isComplete() && checklist.isComplete();
}

void TrainingSession::generateReport(std::ostream& out) const
{
    const std::size_t attempts = correctActions + totalMistakes();
    const std::size_t accuracy = attempts == 0 ? 0 : correctActions * 100 / attempts;

    out << "=== Training report ===\n"
        << "Session #" << sessionId << '\n'
        << "Role: " << toString(userRole) << '\n'
        << "Flow progress: " << flow.completedSteps() << "/" << flow.totalSteps()
        << (flow.isComplete() ? " (complete)" : " (incomplete)") << '\n'
        << "Correct actions: " << correctActions << '\n'
        << "Mistakes: " << totalMistakes() << " (out of order: " << wrongOrder << ", wrong role: " << wrongRole
        << ", wrong action: " << wrongActions << ", checklist: " << checklistMistakes << ")\n"
        << "Checklist: " << (checklist.isComplete() ? "complete" : "incomplete")
        << " (cockpit checks: " << checklist.countCockpitChecks() << ")\n"
        << "Accuracy: " << accuracy << "%\n";
}

const Cockpit& TrainingSession::getCockpit() const
{
    return cockpit;
}

const Flow& TrainingSession::getFlow() const
{
    return flow;
}

const Checklist& TrainingSession::getChecklist() const
{
    return checklist;
}

bool TrainingSession::undo(std::ostream& out)
{
    if (cockpitHistory.empty())
    {
        out << "Nothing to undo.\n";
        return false;
    }
    cockpit = cockpitHistory.pop();
    flow = flowHistory.pop();
    out << "Last action undone.\n";
    return true;
}

std::size_t TrainingSession::undoAvailable() const
{
    return cockpitHistory.size();
}

std::size_t TrainingSession::getSessionsStarted()
{
    return nextSessionId - 1;
}

std::ostream& operator<<(std::ostream& os, const TrainingSession& session)
{
    os << "Role: " << toString(session.userRole) << '\n' << session.cockpit << session.flow << session.checklist;
    return os;
}