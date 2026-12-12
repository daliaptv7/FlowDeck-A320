//
// Created by Dalia-Teodora Petrovici on 12/12/2026.
//

#ifndef OOP_PROCEDURESTEPFACTORY_H
#define OOP_PROCEDURESTEPFACTORY_H

#include <cstddef>
#include <string>
#include <vector>
#include <istream>
#include <memory>

#include "Checklist.h"
#include "ProcedureStep.h"

class ProcedureStepFactory
{
public:
    ProcedureStepFactory() = delete; // doar funcții statice
    static std::unique_ptr<ProcedureStep> create(const std::string& line, std::size_t lineNumber);
    static Checklist loadChecklist(std::istream& in);
private:
    static std::vector<std::string> split(const std::string& line, char separator);
};

#endif //OOP_PROCEDURESTEPFACTORY_H
