//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#ifndef OOP_ROLE_H
#define OOP_ROLE_H

#include <optional>
#include <string>

// Rolul unui pilot: Pilot Flying sau Pilot Monitoring.
enum class Role
{
    PF,
    PM
};

std::string toString(Role role);
std::optional<Role> roleFromString(const std::string& text);

#endif //OOP_ROLE_H
