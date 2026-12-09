//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#include "Checklist.h"

#include <algorithm>
#include <iostream>

#include "SwitchCheck.h"

Checklist::Checklist(const std::string& newName)
    : name(newName)
{
}

Checklist::Checklist(const Checklist& other)
    : name(other.name), currentIndex(other.currentIndex)
{
    for (const auto& item : other.items)
    {
        items.push_back(item->clone()); //item->clone() creeaza copia si o adaug in vectorul nostru
    }
}

Checklist& Checklist::operator=(const Checklist& other)
{
    if (this != &other)
    {
        name = other.name;
        currentIndex = other.currentIndex;
        items.clear();
        for (const auto& item : other.items)
        {
            items.push_back(item->clone()); //item->clone() creeaza copia si o adaug in vectorul nostru
        }
    }
    return *this;
}

void Checklist::addItem(std::unique_ptr<ProcedureStep> item)
{
    items.push_back(std::move(item));
}

const ProcedureStep* Checklist::currentItem() const
{
    if (isComplete())
    {
        return nullptr;
    }
    return items[currentIndex].get();
}

bool Checklist::answerCurrent(const std::string& response, const Cockpit& cockpit)
{
    if (isComplete())
    {
        return false;
    }
    if (items[currentIndex]->evaluate(response, cockpit))
    {
        ++currentIndex;
        return true;
    }
    return false;
}

bool Checklist::isComplete() const
{
    return currentIndex >= items.size();
}

std::size_t Checklist::countCockpitChecks() const
{
    return static_cast<std::size_t>(std::count_if(items.begin(), items.end(),
        [](const std::unique_ptr<ProcedureStep>& item) { return dynamic_cast<const SwitchCheck*>(item.get()) != nullptr; }));
}

std::ostream& operator<<(std::ostream& os, const Checklist& checklist)
{
    os << "Checklist: " << checklist.name << " (" << checklist.currentIndex << "/" << checklist.items.size() << ")\n";
    for (std::size_t i = 0; i < checklist.items.size(); ++i)
    {
        os << (i < checklist.currentIndex ? "  [x] " : "  [ ] ") << *checklist.items[i] << '\n';
    }
    return os;
}