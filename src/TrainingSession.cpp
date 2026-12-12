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
                        sessionId(nextSessionId++), history(10), actionLog(50)
{
}

void TrainingSession::runCopilotSteps(std::ostream& out)
{
    const FlowStep* step = flow.expectedStep();
    while (step != nullptr && step->getRole() != userRole)
    {
        out << "Copilot " << *step << '\n';
        actionLog.push("Copilot " + toString(step->getRole()) + ": " + step->getControlId()
                       + (step->getExpectedState() ? " ON" : " OFF"));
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
    printInstructions(out);
    out << "Session started as " << toString(userRole) << ".\n";
    runCopilotSteps(out);
    out << '\n' << cockpit;
}

void TrainingSession::printInstructions(std::ostream& out) const
{
    out << "=== How to play ===\n"
        << "You are " << toString(userRole) << ". The virtual crewmate does the other pilot's steps.\n"
        << "1) Do the flow: choose 3 (or type the action directly), e.g. B ON.\n"
        << "2) When the flow is complete, answer the checklist with option 5.\n"
        << "Mistakes are counted. A wrong switch still moves: use 6 (Undo) to revert it.\n"
        << "Stuck? Choose 8 (Hint). Option 7 shows what happened so far.\n\n";
}

void TrainingSession::hint(std::ostream& out)
{
    ++hintsUsed;
    const FlowStep* step = flow.expectedStep();
    if (step != nullptr)
    {
        out << "Hint - next flow step: " << *step << '\n'
        << "Type: " << step->getControlId() << (step->getExpectedState() ? " ON" : " OFF") << '\n';
        return;
    }
    const ProcedureStep* item = checklist.currentItem();
    
    if (item != nullptr)
    {
        out << "Hint - checklist: " << item->hint() << '\n';
        return;
    }
    out << "Nothing left to do. Choose 0 to see your report.\n";
}

/* Proceseaza o actiune a utilizatorului:
   1. salveaza o poza a sesiunii (Memento) pentru Undo;
   2. o valideaza fata de flow (ordine si rol);
   3. daca e corecta, o aplica, iar copilotul continua;
   4. daca e gresita, switch-ul se muta totusi, flow-ul nu avanseaza, greseala e numarata, iar utilizatorul o poate anula cu Undo. */
StepResult TrainingSession::processAction(const std::string& controlId, bool state, std::ostream& out)
{
    if (!cockpit.hasControl(controlId))
    {
        ++wrongActions;
        out << "Unknown control: " << controlId << '\n';
        return StepResult::WrongAction;
    }

    const SessionMemento before = createMemento();
    const std::string actionText = toString(userRole) + ": " + controlId + (state ? " ON" : " OFF");

    const StepResult result = flow.validateAction(controlId, state, userRole);
    if (result == StepResult::Correct)
    {
        history.push(before);
        ++correctActions;
        cockpit.performAction(controlId, state);
        actionLog.push(actionText);
        out << "Correct.\n";
        runCopilotSteps(out);
        return result;
    }
    if (result == StepResult::FlowComplete)
    {
        out << "The flow is already complete.\n";
        return result;
    }

    const bool switchMoved = cockpit.isControlOn(controlId) != state;
    if (switchMoved)
    {
        history.push(before);
        cockpit.performAction(controlId, state);
        actionLog.push(actionText + " (mistake)");
    }

    switch (result)
    {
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
    case StepResult::Correct:
    case StepResult::FlowComplete:
        break;
    }
    if (switchMoved)
    {
        out << "The switch moved anyway. Use Undo to revert it.\n";
    }
    else
    {
        out << "Nothing changed: the switch was already in that state.\n";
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
        << "Accuracy: " << accuracy << "%\n"
        << "Accuracy: " << accuracy << "%\n"
        << "Hints used: " << hintsUsed << '\n';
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

SessionMemento TrainingSession::createMemento() const
{
    return SessionMemento(cockpit, flow);
}

void TrainingSession::restore(const SessionMemento& memento)
{
    cockpit = memento.cockpit;
    flow = memento.flow;
}

bool TrainingSession::undo(std::ostream& out)
{
    if (history.empty())
    {
        out << "Nothing to undo.\n";
        return false;
    }
    restore(history.pop());
    actionLog.push("Undo");
    out << "Last action undone.\n";
    return true;
}

std::size_t TrainingSession::undoAvailable() const
{
    return history.size();
}

void TrainingSession::printLog(std::ostream& out) const {
    out << "Action log:\n";
    actionLog.print(out);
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