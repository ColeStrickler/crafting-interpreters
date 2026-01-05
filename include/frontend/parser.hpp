#ifndef LOX_PARSER_HPP
#define LOX_PARSER_HPP
#include "ast.hpp"




/*
expression     → equality ;
equality       → comparison ( ( "!=" | "==" ) comparison )* ;
comparison     → term ( ( ">" | ">=" | "<" | "<=" ) term )* ;
term           → factor ( ( "-" | "+" ) factor )* ;
factor         → unary ( ( "/" | "*" ) unary )* ;
unary          → ( "!" | "-" ) unary
               | primary ;
primary        → NUMBER | STRING | "true" | "false" | "nil"
               | "(" expression ")" ;
*/



namespace lox
{

class Parser
{
public:
    Parser(std::vector<lox::Token*> tokens);
    ~Parser();
    ProgramNode* Parse(); 

    StmtNode* stmtBlock();
    StmtNode* whileStatement();
    StmtNode* forLoopStatement();
    StmtNode* ifStatement();
    StmtNode* declaration();
    StmtNode* classDeclaration();
    StmtNode* varDeclaration();
    StmtNode* fnDeclaration();
    StmtNode* statement();
    StmtNode* assignStatement();
    StmtNode* exprStatement();
    StmtNode* printStatement();
    ExpNode* expression(); // return equality()
    ExpNode* equality(); // ==, != 
    ExpNode* comparison(); // >, >=, <, <=
    ExpNode* logical(); // and, or
    ExpNode* term(); //  addition & subtraction
    ExpNode* factor(); // multiplication & division
    ExpNode* unary(); // not & negate
    ExpNode* call();
    ExpNode* finishCall(ExpNode* callee);
    ExpNode* primary(); 
    


    bool match(const std::vector<TokenType>& types); // returns true if current token matches any given types
    bool check(TokenType type); // only looks at token, never consume
    Token* advance(); // inc m_Loc by 1
    bool isAtEnd();
    Token* consume(TokenType type, const std::string& msg);
    Token* peek();
    Token* peekAhead(int n);
    Token* previous();



private:
    std::vector<lox::Token*> m_Tokens;
    int m_Loc;
};


}









#endif