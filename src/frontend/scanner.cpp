#include "scanner.hpp"
#include "error.hpp"


using namespace lox;


lox::Position::Position(int line, int start_col, int end_col) : m_Line(line), m_StartCol(start_col), m_EndCol(end_col)
{
}

std::string lox::Position::toString()
{
    return "Line: " + std::to_string(m_Line) + ", " + std::to_string(m_StartCol) + "-" + std::to_string(m_EndCol);
}

lox::Token::Token(Position pos, TokenType type) : m_Pos(pos), m_Type(type)
{
}

lox::Token::~Token()
{
}

std::string lox::Token::toString()
{
    return TokenTypeToString(m_Type) + ": " + m_Pos.toString();
}

TokenType lox::Token::GetType()
{
    return m_Type;
}

lox::IdentifierToken::IdentifierToken(Position pos, TokenType type, std::string id) : Token(pos, type), m_ID(id)
{
}

lox::IdentifierToken::~IdentifierToken()
{
}

std::string lox::IdentifierToken::toString()
{
    return TokenTypeToString(m_Type) + ": " + m_ID + " : " + m_Pos.toString();
}

lox::StringToken::StringToken(Position pos, TokenType type, std::string str) : Token(pos, type), m_String(str)
{
}

lox::StringToken::~StringToken()
{
}

std::string lox::StringToken::toString()
{
    return TokenTypeToString(m_Type) + ": " + m_String + " : " + m_Pos.toString();
}

lox::NumberToken::NumberToken(Position pos, TokenType type, std::string num) : Token(pos, type), m_Num(num)
{

}

lox::NumberToken::~NumberToken()
{
}

std::string lox::NumberToken::toString()
{
    return TokenTypeToString(m_Type) + ": " + m_Num + " : " + m_Pos.toString();
}

std::string lox::TokenTypeToString(lox::TokenType type)
{
    switch (type)
    {
        case lox::TokenType::LEFT_PAREN: return "LEFT_PAREN";
        case lox::TokenType::RIGHT_PAREN: return "RIGHT_PAREN";
        case lox::TokenType::LEFT_BRACE: return "LEFT_BRACE";
        case lox::TokenType::RIGHT_BRACE: return "RIGHT_BRACE";
        case lox::TokenType::COMMA: return "COMMA";
        case lox::TokenType::DOT: return "DOT";
        case lox::TokenType::MINUS: return "MINUS";
        case lox::TokenType::PLUS: return "PLUS";
        case lox::TokenType::SEMICOLON: return "SEMICOLON";
        case lox::TokenType::SLASH: return "SLASH";
        case lox::TokenType::STAR: return "STAR";
        case lox::TokenType::BANG: return "BANG";
        case lox::TokenType::BANG_EQUAL: return "BANG_EQUAL";
        case lox::TokenType::EQUAL: return "EQUAL";
        case lox::TokenType::EQUAL_EQUAL: return "EQUAL_EQUAL";
        case lox::TokenType::GREATER: return "GREATER";
        case lox::TokenType::GREATER_EQUAL: return "GREATER_EQUAL";
        case lox::TokenType::LESS: return "LESS";
        case lox::TokenType::LESS_EQUAL: return "LESS_EQUAL";
        case lox::TokenType::IDENTIFIER: return "IDENTIFIER";
        case lox::TokenType::STRING: return "STRING";
        case lox::TokenType::NUMBER: return "NUMBER";
        case lox::TokenType::AND: return "AND";
        case lox::TokenType::CLASS: return "CLASS";
        case lox::TokenType::ELSE: return "ELSE";
        case lox::TokenType::FALSE: return "FALSE";
        case lox::TokenType::FUN: return "FUN";
        case lox::TokenType::FOR: return "FOR";
        case lox::TokenType::IF: return "IF";
        case lox::TokenType::NIL: return "NIL";
        case lox::TokenType::OR: return "OR";
        case lox::TokenType::PRINT: return "PRINT";
        case lox::TokenType::RETURN: return "RETURN";
        case lox::TokenType::SUPER: return "SUPER";
        case lox::TokenType::THIS: return "THIS";
        case lox::TokenType::TRUE: return "TRUE";
        case lox::TokenType::VAR: return "VAR";
        case lox::TokenType::WHILE: return "WHILE";
        case lox::TokenType::END_OF_FILE: return "END_OF_FILE";
        default: return "UNKNOWN";
    }
}


lox::Scanner::Scanner() : m_Line(1), m_StartCol(0), m_CurrentCol(0), m_StartLine(1), m_AbsoluteCurr(0)
{
}

lox::Scanner::~Scanner()
{
}

void lox::Scanner::scanTokens(const std::string &lox_script)
{
    m_CurrentScript = lox_script;

    while (!isAtEnd())
    {
        m_StartCol = m_CurrentCol;
        m_StartLine = m_Line;
        m_AbsoluteStart = m_AbsoluteCurr;
        scanSingleToken();
    }

    m_Tokens.push_back(new Token(Position(m_Line, m_StartCol, m_CurrentCol), TokenType::END_OF_FILE));
}

std::string lox::Scanner::dumpTokenString()
{
    std::string ret;

    for (auto &tok : m_Tokens)
    {
        ret += tok->toString() + "\n";
    }

    return ret;
}

bool lox::Scanner::hasError()
{
    return m_HasError;
}

std::vector<Token *> lox::Scanner::GetTokens()
{
    return m_Tokens;
}

bool lox::Scanner::isAtEnd()
{
    return m_AbsoluteCurr >= (m_CurrentScript.size());
}

void lox::Scanner::setError()
{
    m_HasError = true;
}

void lox::Scanner::scanSingleToken()
{
    char c = advance();
    switch (c)
    {
    case '(':
        addToken(TokenType::LEFT_PAREN);
        break;
    case ')':
        addToken(TokenType::RIGHT_PAREN);
        break;
    case '{':
        addToken(TokenType::LEFT_BRACE);
        break;
    case '}':
        addToken(TokenType::RIGHT_BRACE);
        break;
    case ',':
        addToken(TokenType::COMMA);
        break;
    case '.':
        addToken(TokenType::DOT);
        break;
    case '-':
        addToken(TokenType::MINUS);
        break;
    case '+':
        addToken(TokenType::PLUS);
        break;
    case ';':
        addToken(TokenType::SEMICOLON);
        break;
    case '*':
        addToken(TokenType::STAR);
        break;
    case '!':
        addToken(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG);
        break;
    case '=':
        addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL);
        break;
    case '<':
        addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
        break;
    case '>':
        addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
        break;
    case '/':
        if (match('/')) { // comment until the end of the line
            while (getCurrentChar() != '\n' && !isAtEnd()) advance();
        }
        else {
            addToken(TokenType::SLASH);
        }
        break;
    case ' ':
    case '\r':
    case '\t':
        break; // Ignore whitespace.
    case '\n':
        m_Line++;
        m_StartCol = 0;
        m_CurrentCol = 0;
        break;
    case '"': scanString(); break;
    default:
    {
        if (isDigit(c))
            scanNumber();
        else if (isAlphaNumeric(c))
            scanIdentifier();
        else
        {
            auto err = new lox::Error(Position(m_Line, m_CurrentCol, m_CurrentCol), lox::ERRORTYPE::SCANNER_UNEXPECTED);
            err->Report();
            setError();
        }
        break;
        //err->Crash(); --> we keep scanning
    }
    }
}

void lox::Scanner::scanString()
{
    while (getCurrentChar() != '"' && !isAtEnd()) {
      if (getCurrentChar() == '\n') m_Line++;
      advance();
    }

    if (isAtEnd()) {
        auto err = new lox::Error(Position(m_Line, m_CurrentCol, m_CurrentCol), lox::ERRORTYPE::SCANNER_UNTERMINATEDSTRING);
        err->Report();
        return;
    }

    // The closing ".
    advance();

    std::string str = m_CurrentScript.substr(m_AbsoluteStart+1, m_AbsoluteCurr-m_AbsoluteStart-2);
    addStringToken(str);
}

void lox::Scanner::scanNumber()
{
    while (isDigit(getCurrentChar())) advance();
    if (getCurrentChar() == '.' && isDigit(getNextChar())) {
        // Consume the "."
        advance();

        while (isDigit(getCurrentChar())) advance();
    }

    addNumberToken(m_CurrentScript.substr(m_AbsoluteStart, m_AbsoluteCurr-m_AbsoluteStart));
}

void lox::Scanner::scanIdentifier()
{
    while (isAlphaNumeric(getCurrentChar())) advance();
    std::string id = m_CurrentScript.substr(m_AbsoluteStart, m_AbsoluteCurr-m_AbsoluteStart);
    if (keywords.find(id) != keywords.end())
    {
        auto type = keywords.at(id);
        addToken(type);
    }
    else
        addIDToken(id);
}

void lox::Scanner::addToken(TokenType type)
{
    m_Tokens.push_back(new Token(Position(m_StartLine, m_StartCol, m_CurrentCol), type));
}

void lox::Scanner::addNumberToken(std::string num)
{
    m_Tokens.push_back(new NumberToken(Position(m_StartLine, m_StartCol, m_CurrentCol), TokenType::NUMBER, num));
}

void lox::Scanner::addStringToken(const std::string &str)
{
    m_Tokens.push_back(new StringToken(Position(m_StartLine, m_StartCol, m_CurrentCol), TokenType::STRING, str));
}

void lox::Scanner::addIDToken(const std::string &str)
{
    m_Tokens.push_back(new IdentifierToken(Position(m_StartLine, m_StartCol, m_CurrentCol), TokenType::IDENTIFIER, str));
}

char lox::Scanner::advance()
{
    assert(m_AbsoluteCurr < m_CurrentScript.size());
    m_CurrentCol++;
    return m_CurrentScript[m_AbsoluteCurr++];
}

char lox::Scanner::getCurrentChar()
{
    if (isAtEnd()) return '\0';
    return m_CurrentScript[m_AbsoluteCurr];
}

char lox::Scanner::getNextChar()
{
    if (m_AbsoluteCurr + 1 < m_CurrentScript.size())
        return m_CurrentScript[m_AbsoluteCurr+1];
    return '\0';
}

bool lox::Scanner::match(char expected)
{
    if (isAtEnd())
        return false;

    if (getCurrentChar() != expected)
        return false;

    m_CurrentCol++;
    m_AbsoluteCurr++;
    return true;
}

bool lox::Scanner::isDigit(char c)
{
    return c >= '0' && c <= '9';
}

bool lox::Scanner::isAlpha(char c)
{
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
            c == '_';
}

bool lox::Scanner::isAlphaNumeric(char c)
{
    return isAlpha(c) || isDigit(c);
}
