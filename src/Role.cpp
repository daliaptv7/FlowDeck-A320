//
// Created by Dalia-Teodora Petrovici on 09/12/2026.
//

#include "Role.h"

std::string toString(Role role)
{
    return role == Role::PF ? "PF" : "PM";
}

std::optional<Role> roleFromString(const std::string& text)
{
    if (text == "PF")
    {
        return Role::PF;
    }
    if (text == "PM")
    {
        return Role::PM;
    }
    return std::nullopt;
}
