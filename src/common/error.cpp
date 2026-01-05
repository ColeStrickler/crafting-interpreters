#include "error.hpp"

#include "scanner.hpp"

lox::Error::Error(Position pos, ERRORTYPE type) : m_Position(pos), m_Type(type)
{
}

lox::Error::~Error()
{
}

void lox::Error::Report()
{
    std::string error = ErrorTypeToString(m_Type) + " at  " + m_Position.toString() + "\n";
    std::cerr << error << std::endl;
}

void lox::Error::Crash()
{
    exit(-1);
}

std::string lox::ErrorTypeToString(ERRORTYPE type)
{
    switch (type)
    {
        case ERRORTYPE::SCANNER_UNEXPECTED: return "ERRORTYPE::SCANNER_UNEXPECTED";
        case ERRORTYPE::SCANNER_UNTERMINATEDSTRING: return "ERRORTYPE::SCANNER_UNTERMINATEDSTRING";
        default:
            return "ERRORTYPE::UNKNOWN";
    }
}
