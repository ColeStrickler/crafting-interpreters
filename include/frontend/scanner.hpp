#ifndef LOX_SCANNER_H
#define LOX_SCANNER_H
#include "common.hpp"
#include <vector>
#include <unordered_map>

namespace lox
{



class Position
{
public:
    Position(int line, int start_col, int end_col);
    std::string toString();
    int m_Line;
    int m_StartCol;
    int m_EndCol;

};

enum TokenType {
  // Single-character tokens.
  LEFT_PAREN, RIGHT_PAREN, LEFT_BRACE, RIGHT_BRACE,
  COMMA, DOT, MINUS, PLUS, SEMICOLON, SLASH, STAR,

  // One or two character tokens.
  BANG, BANG_EQUAL,
  EQUAL, EQUAL_EQUAL,
  GREATER, GREATER_EQUAL,
  LESS, LESS_EQUAL,

  // Literals.
  IDENTIFIER, STRING, NUMBER,

  // Keywords.
  AND, CLASS, ELSE, FALSE, FUN, FOR, IF, NIL, OR,
  PRINT, RETURN, SUPER, THIS, TRUE, VAR, WHILE,

  END_OF_FILE
};
static const std::unordered_map<std::string, TokenType> keywords = {
    {"and",    TokenType::AND},
    {"class",  TokenType::CLASS},
    {"else",   TokenType::ELSE},
    {"false",  TokenType::FALSE},
    {"for",    TokenType::FOR},
    {"function",    TokenType::FUN},
    {"if",     TokenType::IF},
    {"nil",    TokenType::NIL},
    {"or",     TokenType::OR},
    {"print",  TokenType::PRINT},
    {"return", TokenType::RETURN},
    {"super",  TokenType::SUPER},
    {"this",   TokenType::THIS},
    {"true",   TokenType::TRUE},
    {"var",    TokenType::VAR},
    {"while",  TokenType::WHILE}
};




std::string TokenTypeToString(TokenType type);


class Token
{
public:
    Token(Position pos, TokenType type);
    ~Token();

    virtual std::string toString();
    TokenType GetType();
    virtual std::string GetLiteral() const {return "";};
    Position GetPos() {return m_Pos; }
    int GetLine() {return GetPos().m_Line;}

protected:
    Position m_Pos;
    TokenType m_Type;

};


class IdentifierToken : public Token
{
public:
    IdentifierToken(Position pos, TokenType type, std::string id);
    ~IdentifierToken();

    std::string toString() override;
    std::string GetLiteral() const override { return m_ID; }
private:
    std::string m_ID;

};

class StringToken : public Token
{
public:
    StringToken(Position pos, TokenType type, std::string str);
    ~StringToken();
    std::string toString() override;
    std::string GetLiteral() const override { return m_String; }
private:
    std::string m_String;

};

class NumberToken : public Token
{
public:
    NumberToken(Position pos, TokenType type, std::string num);
    ~NumberToken();
    std::string toString() override;
    std::string GetLiteral() const override { return m_Num; }
private:
    std::string m_Num;

};




class Scanner
{
public:
    Scanner();
    ~Scanner();
    void scanTokens(const std::string& lox_script);
    std::string dumpTokenString();
    
    bool hasError();
    std::vector<Token*> GetTokens();
private:
    void setError();
    bool isAtEnd();
    void scanSingleToken();
    void scanString();
    void scanNumber();
    void scanIdentifier();

    void addToken(lox::TokenType type);
    void addNumberToken(std::string num);
    void addStringToken(const std::string& str);
    void addIDToken(const std::string& str);
    char advance();
    char getCurrentChar();
    char getNextChar();
    bool match(char expected);
    bool isDigit(char c);
    bool isAlpha(char c);
    bool isAlphaNumeric(char c);


    std::string m_CurrentScript;
    bool m_HasError;
    int m_Line;
    int m_StartLine;
    int m_CurrentCol;
    int m_StartCol;
    int m_AbsoluteCurr;
    int m_AbsoluteStart;

    std::vector<Token*> m_Tokens;

};



}


#endif