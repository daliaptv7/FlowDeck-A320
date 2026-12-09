//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#include "TrainingSession.h"

#include <iostream>

TrainingSession::TrainingSession(const Cockpit& newCockpit, const Flow& newFlow, Role newUserRole)
    : cockpit(newCockpit), flow(newFlow), userRole(newUserRole)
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
    return wrongOrder + wrongRole + wrongActions;
}

void TrainingSession::start(std::ostream& out)
{
    out << "Session started as " << toString(userRole) << ".\n";
    runCopilotSteps(out);
}


StepResult TrainingSession::processAction(const std::string& controlId, bool state, std::ostream& out)
{
    if (!cockpit.hasControl(controlId))
    {
        ++wrongActions;
        out << "Unknown control: " << controlId << '\n';
        return StepResult::WrongAction;
    }

    const StepResult result = flow.validateAction(controlId, state, userRole);
    switch (result)
    {
    case StepResult::Correct:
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

bool TrainingSession::isFinished() const
{
    return flow.isComplete();
}

void TrainingSession::generateReport(std::ostream& out) const
{
    const std::size_t attempts = correctActions + totalMistakes();
    const std::size_t accuracy = attempts == 0 ? 0 : correctActions * 100 / attempts;

    out << "=== Training report ===\n"
        << "Role: " << toString(userRole) << '\n'
        << "Flow progress: " << flow.completedSteps() << "/" << flow.totalSteps()
        << (flow.isComplete() ? " (complete)" : " (incomplete)") << '\n'
        << "Correct actions: " << correctActions << '\n'
        << "Mistakes: " << totalMistakes() << " (out of order: " << wrongOrder << ", wrong role: " << wrongRole
        << ", wrong action: " << wrongActions << ")\n"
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

std::ostream& operator<<(std::ostream& os, const TrainingSession& session)
{
    os << "Role: " << toString(session.userRole) << '\n' << session.cockpit << session.flow;
    return os;
}