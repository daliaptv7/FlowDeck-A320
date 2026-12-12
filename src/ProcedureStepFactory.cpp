//
// Created by Dalia-Teodora Petrovici on 12/12/2026.
//

#include "ProcedureStepFactory.h"

#include <optional>
#include <sstream>

#include "CrossCheck.h"
#include "Exceptions.h"
#include "Role.h"
#include "SwitchCheck.h"
#include "VerbalCallout.h"

std::vector<std::string> ProcedureStepFactory::split(const std::string& line, char separator)
{
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, separator))
    {
        fields.push_back(field);
    }

    return fields;
}

std::unique_ptr<ProcedureStep> ProcedureStepFactory::create(const std::string& line, std::size_t lineNumber)
{
    const std::vector<std::string> fields = split(line, ';');
    if (fields.size() < 4)
    {
        throw ParseError(lineNumber, line);
    }
    const std::optional<Role> role = roleFromString(fields[1]);
    const std::string& type = fields[0];
    if (!role.has_value())
    {
        throw ParseError(lineNumber, line);
    }
    const std::string& challenge = fields[2];
    const std::string& answer = fields[3];

    if (type == "SWITCH" && fields.size() == 6)
    {
        return std::make_unique<SwitchCheck>(challenge, answer, *role, fields[4], fields[5] == "ON");
    }
    if (type == "VERBAL" && fields.size() == 4)
    {
        return std::make_unique<VerbalCallout>(challenge, answer, *role);
    }
    if (type == "CROSS" && fields.size() == 4)
    {
        return std::make_unique<CrossCheck>(challenge, answer, *role);
    }
    throw ParseError(lineNumber, line);
}

Checklist ProcedureStepFactory::loadChecklist(std::istream& in)
{
    std::string name;
    std::getline(in, name);
    Checklist checklist(name);

    std::string line;
    std::size_t lineNumber = 1;
    while (std::getline(in, line))
    {
       ++lineNumber;
       if (line.empty())
       {
           continue;
       }
       checklist.addItem(create(line, lineNumber));
    }
     return checklist;
}