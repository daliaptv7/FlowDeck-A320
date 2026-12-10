//
// Created by Dalia-Teodora Petrovici on 10/12/2026.
//

#ifndef OOP_EXCEPTIONS_H
#define OOP_EXCEPTIONS_H

#include <cstddef>
#include <stdexcept>
#include <string>

// Baza tuturor erorilor din FlowDeck
class FlowDeckError : public std::runtime_error
{
    public:
    explicit FlowDeckError(const std::string& message);
};

// Fisierul de date nu poate fi deschis
class DataFileError : public FlowDeckError
{
    public:
    explicit DataFileError(const std::string& fileName);
};

// O linie dintr-un fisier de date este invalida
class ParseError : public FlowDeckError
{
    public:
    ParseError(std::size_t lineNumber, const std::string& line);
};

#endif //OOP_EXCEPTIONS_H

