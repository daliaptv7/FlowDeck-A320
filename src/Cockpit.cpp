//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#include "Cockpit.h"

#include <algorithm>
#include <iostream>

Control* Cockpit::findControl(const std::string& id)
{
    auto it = std::find_if(controls.begin(), controls.end(),
                           [&id](const Control& control) { return control.getId() == id; });
    if (it == controls.end())
    {
        return nullptr;
    }
    return &(*it);
}

Cockpit Cockpit::fromStream(std::istream& is)
{
    Cockpit cockpit;
    Control control("", "", "");
    while (is >> control)
    {
        cockpit.addControl(control);
    }
    return cockpit;
}

bool Cockpit::hasControl(const std::string& id) const
{
    return std::any_of(controls.begin(), controls.end(),
                       [&id](const Control& control) { return control.getId() == id; });
}

bool Cockpit::isControlOn(const std::string& id) const
{
    return std::any_of(controls.begin(), controls.end(),
                       [&id](const Control& control) { return control.getId() == id && control.isOn(); });
}

bool Cockpit::addControl(const Control& control)
{
    if (std::find(controls.begin(), controls.end(), control) != controls.end())
    {
        return false;
    }
    controls.push_back(control);
    return true;
}

ActionResult Cockpit::performAction(const std::string& id, bool newState)
{
    Control* control = findControl(id);
    if (control == nullptr)
    {
        return ActionResult::UnknownControl;
    }
    if (control->isOn() == newState)
    {
        return ActionResult::AlreadyInState;
    }
    control->setState(newState);
    return ActionResult::Applied;
}

std::size_t Cockpit::countActive() const
{
    return static_cast<std::size_t>(std::count_if(controls.begin(), controls.end(),
                                                  [](const Control& control) { return control.isOn(); }));
}


std::ostream& operator<<(std::ostream& os, const Cockpit& cockpit)
{
    std::vector<Control> sorted = cockpit.controls;
    std::sort(sorted.begin(), sorted.end());

    for (const Control& control : sorted)
    {
        os << control << '\n';
    }
    os << "Active controls: " << cockpit.countActive() << "/" << cockpit.controls.size() << '\n';
    return os;
}
