//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#include "Flow.h"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <sstream>
#include "Exceptions.h"

Flow::Flow(const std::string& newName)
    : name(newName)
{
}

void Flow::addStep(const FlowStep& step)
{
    steps.push_back(step);
}

const FlowStep* Flow::findLaterStep(const std::string& controlId, bool state) const
{
    if (currentIndex + 1 >= steps.size())
    {
        return nullptr;
    }
    auto first = std::next(steps.begin(), static_cast<std::ptrdiff_t>(currentIndex + 1));
    auto it = std::find_if(first, steps.end(),
                           [&controlId, state](const FlowStep& step) { return step.matches(controlId, state); });
    if (it == steps.end())
    {
        return nullptr;
    }
    return &(*it);
}

StepResult Flow::validateAction(const std::string& controlId, bool state, Role actor)
{
    if (isComplete())
    {
        return StepResult::FlowComplete;
    }

    const FlowStep& expected = steps[currentIndex];
    if (expected.matches(controlId, state))
    {
        if (expected.getRole() != actor)
        {
            return StepResult::WrongRole;
        }
        ++currentIndex;
        return StepResult::Correct;
    }

    const FlowStep* later = findLaterStep(controlId, state);
    if (later == nullptr)
    {
        return StepResult::WrongAction;
    }
    return later->getRole() != actor ? StepResult::WrongRole : StepResult::OutOfOrder;
}

const FlowStep* Flow::expectedStep() const
{
    if (isComplete())
    {
        return nullptr;
    }
    return &steps[currentIndex];
}

bool Flow::isComplete() const
{
    return currentIndex >= steps.size();
}

std::size_t Flow::completedSteps() const
{
    return currentIndex;
}

std::size_t Flow::totalSteps() const
{
    return steps.size();
}

std::ostream& operator<<(std::ostream& os, const Flow& flow)
{
    os << "Flow: " << flow.name << " (" << flow.currentIndex << "/" << flow.steps.size() << ")\n";
    for (std::size_t i = 0; i < flow.steps.size(); ++i)
    {
        os << (i < flow.currentIndex ? "  [x] " : "  [ ] ") << flow.steps[i] << '\n';
    }
    return os;
}

Flow Flow::fromStream(std::istream& is)
{
    std::string flowName;
    std::getline(is, flowName);
    Flow flow(flowName);

    std::size_t lineNumber = 1;
    std::string line;
    while (std::getline(is, line))
    {
        lineNumber++;

        if (line.empty())
        {
            continue;
        }

        std::istringstream lineStream(line);
        std::string roleText;
        std::string controlId;
        std::string stateText;
        if (!(lineStream >> roleText >> controlId >> stateText))
        {
            throw ParseError(lineNumber, line);
        }
        const std::optional<Role> role = roleFromString(roleText);
        if (!role.has_value() || (stateText != "ON" && stateText != "OFF"))
        {
            throw ParseError(lineNumber, line);
        }
        std::string description;
        std::getline(lineStream >> std::ws, description);
        flow.addStep(FlowStep(controlId, stateText == "ON", *role, description));
    }
    return flow;
}