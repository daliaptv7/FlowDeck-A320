//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#include "Control.h"

#include <iostream>

Control::Control(const std::string& newId, const std::string& newName, const std::string& newPanel, bool newOn)
    : id(newId), name(newName), panel(newPanel), on(newOn)
{
}

Control::Control(const std::string& newId, const std::string& newName, const std::string& newPanel)
    : Control(newId, newName, newPanel, false)
{
}

Control::Control(const Control& other)
    : id(other.id), name(other.name), panel(other.panel), on(other.on)
{
}

Control& Control::operator=(const Control& other)
{
    if (this != &other)
    {
        id = other.id;
        name = other.name;
        panel = other.panel;
        on = other.on;
    }
    return *this;
}

Control::~Control()
{
}

const std::string& Control::getId() const
{
    return id;
}

const std::string& Control::getPanel() const
{
    return panel;
}

bool Control::isOn() const
{
    return on;
}

void Control::setState(bool newState)
{
    on = newState;
}

bool Control::operator==(const Control& other) const
{
    return id == other.id;
}

std::ostream& operator<<(std::ostream& os, const Control& control)
{
    os << "[" << control.panel << "] " << control.id << " - " << control.name
       << ": " << (control.on ? "ON" : "OFF");
    return os;
}

std::istream& operator>>(std::istream& is, Control& control)
{
    std::string state;
    is >> control.id >> control.name >> control.panel >> state;
    control.on = (state == "ON");
    return is;
}

bool operator<(const Control& a, const Control& b)
{
    if (a.getPanel() != b.getPanel())
    {
        return a.getPanel() < b.getPanel();
    }
    return a.getId() < b.getId();
}