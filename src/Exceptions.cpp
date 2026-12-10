//
// Created by Dalia-Teodora Petrovici on 10/12/2026.
//
#include "Exceptions.h"

FlowDeckError::FlowDeckError(const std::string& message)
    : std::runtime_error(message)
{
}

DataFileError::DataFileError(const std::string& fileName)
    : FlowDeckError("Could not open data file: " + fileName)
{
}

ParseError::ParseError(std::size_t lineNumber, const std::string& line)
    : FlowDeckError("Invalid line " + std::to_string(lineNumber) + ": " + line)
{
}