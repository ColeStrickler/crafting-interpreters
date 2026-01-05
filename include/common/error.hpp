#ifndef LOX_ERROR_HPP
#define LOX_ERROR_HPP

#include <string>
#include <iostream>
#include "scanner.hpp"

struct Position;

namespace lox
{

    enum ERRORTYPE
    {
        SCANNER_UNEXPECTED,
        SCANNER_UNTERMINATEDSTRING
    };

    enum ERRORLEVEL
    {

    };

    std::string ErrorTypeToString(ERRORTYPE type);

    class Error
    {
    public:
        Error(Position pos, ERRORTYPE type);
        ~Error();
        void Report();
    private:

        void Crash();
        ERRORTYPE m_Type;
        Position m_Position;
    };

}

#endif