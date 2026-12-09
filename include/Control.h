//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#ifndef OOP_CONTROL_H
#define OOP_CONTROL_H
#include <string>
#include <iosfwd>

class Control
{
private:
    std::string id;
    std::string name;
    std::string panel;
    bool on;

public:
    Control(const std::string& newId, const std::string& newName, const std::string& newPanel, bool newOn);
    Control(const std::string& newId, const std::string& newName, const std::string& newPanel);
    Control(const Control& other);
    Control& operator=(const Control& other);
    ~Control();

    const std::string& getId() const;
    const std::string& getPanel() const;
    bool isOn() const;
    void setState(bool newState);

    bool operator==(const Control& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Control& control);
    friend std::istream& operator>>(std::istream& is, Control& control);
};

bool operator<(const Control& a, const Control& b);

#endif //OOP_CONTROL_H