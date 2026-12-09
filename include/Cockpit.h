#ifndef OOP_COCKPIT_H
#define OOP_COCKPIT_H

#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

#include "Control.h"

enum class ActionResult
{
    Applied,
    AlreadyInState,
    UnknownControl
};

class Cockpit
{
private:
    std::vector<Control> controls;

    Control* findControl(const std::string& id);

public:
    Cockpit() = default;

    static Cockpit fromStream(std::istream& is);

    bool addControl(const Control& control);
    bool hasControl(const std::string& id) const;
    bool isControlOn(const std::string& id) const;
    ActionResult performAction(const std::string& id, bool newState);
    std::size_t countActive() const;

    friend std::ostream& operator<<(std::ostream& os, const Cockpit& cockpit);
};

#endif //OOP_COCKPIT_H