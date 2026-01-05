#include "parser.hpp"
#include "parser.hpp"

using namespace lox;

lox::Parser::Parser(std::vector<lox::Token *> tokens) : m_Tokens(tokens), m_Loc(0)
{
}

lox::Parser::~Parser()
{
}

ProgramNode *lox::Parser::Parse()
{
    auto prog = new ProgramNode(0);
    
    while(!isAtEnd())
    {
        
        if(check(TokenType::END_OF_FILE))
        {
            advance();
            break;
        }
        
        prog->AddChild(declaration());
    }
    return prog;
}

StmtNode *lox::Parser::stmtBlock()
{
    int line = peek()->GetLine();
    consume(TokenType::LEFT_BRACE, "Expected LEFT_BRACE.\n");
    auto block = new BlockStmtNode(line);

    while (!check(RIGHT_BRACE) && !isAtEnd()) {
        block->AddChild(declaration());
    }


    consume(TokenType::RIGHT_BRACE, "Expected RIGHT_BRACE.\n");
    return block;
}


StmtNode *lox::Parser::declaration()
{
   if (match({TokenType::VAR}))
        return varDeclaration();
    if (match({TokenType::CLASS}))
        return classDeclaration();
    return statement();
}


StmtNode *lox::Parser::classDeclaration()
{
    int line = peek()->GetLine();
    auto tokName = consume(TokenType::IDENTIFIER, "Expect class name.\n");
    consume(TokenType::LEFT_BRACE, "Expect '{' before class body.");

    std::vector<FunctionDeclNode*> methods;

    while(!check(TokenType::RIGHT_BRACE) && !isAtEnd())
    {
        methods.push_back(static_cast<FunctionDeclNode*>(fnDeclaration()));
    }

    consume(TokenType::RIGHT_BRACE, "Expect '}' after class body.");
    return new ClassDeclNode(methods, line);
}


StmtNode *lox::Parser::varDeclaration()
{
    int line = peek()->GetLine();
    Token* nameTok = consume(TokenType::IDENTIFIER, "Expect ID after VAR.\n");
    ExpNode* init = nullptr;
    if (match({TokenType::EQUAL}))
    {
        init = expression();
    }
    consume(TokenType::SEMICOLON, "Expect ';' after variable declaration.\n");
    
    return new VarDeclNode(nameTok->GetLiteral(), init, line);
}

StmtNode *lox::Parser::fnDeclaration()
{
    int line = peek()->GetLine();
    auto name = consume(TokenType::IDENTIFIER, "Expect ID.\n");
    consume(TokenType::LEFT_PAREN, "Expect LPAREN after function identifier.\n");

    std::vector<std::string> m_Formals;
    if (!check(TokenType::RIGHT_PAREN))
    {
        do {
            assert(m_Formals.size() <= 255);
            m_Formals.push_back(consume(TokenType::IDENTIFIER, "Expect parameter name.\n")->GetLiteral());
        } while(match({TokenType::COMMA}));
    }
    consume(TokenType::RIGHT_PAREN, "Expect ')'.\n");
    auto body = static_cast<BlockStmtNode*>(stmtBlock());
    return new FunctionDeclNode(name->GetLiteral(), m_Formals, body, line);
}

StmtNode *lox::Parser::statement()
{

    if (match({TokenType::PRINT}))
        return printStatement();
    if (match({TokenType::FUN}))
        return fnDeclaration();
    if (check(TokenType::IDENTIFIER))
    {
        auto tokNext = peekAhead(1);
        if (tokNext != nullptr && tokNext->GetType() == TokenType::EQUAL)
            return assignStatement();     
    }
    if (check(TokenType::LEFT_BRACE))
        return stmtBlock();
    if (check(TokenType::IF))
        return ifStatement();
    if (check(TokenType::WHILE))
        return whileStatement();
    if (check(TokenType::FOR))
        return forLoopStatement();

    return exprStatement();
}

StmtNode *lox::Parser::whileStatement()
{
    int line = peek()->GetLine();
    consume(TokenType::WHILE, "Expected 'while'.\n");
    consume(TokenType::LEFT_PAREN, "Expected '('.\n");
    ExpNode* cond = expression();
    consume(TokenType::RIGHT_PAREN, "Expected ')'.\n");
    BlockStmtNode* true_block = static_cast<BlockStmtNode*>(stmtBlock());


    return new WhileStmtNode(cond, true_block, line);
}

StmtNode *lox::Parser::forLoopStatement()
{
     
    int line = peek()->GetLine();
    consume(TokenType::FOR, "Expected 'for'.\n");
    consume(TokenType::LEFT_PAREN, "Expected '('.\n");
    printf("here\n");
    auto init = declaration();
 printf("here2\n");
    auto cond = expression();
   
    consume(TokenType::SEMICOLON, "Expected ';'.\n");
    
    auto iter = statement();
    consume(TokenType::RIGHT_PAREN, "Expected ')'.\n");

    BlockStmtNode* body = static_cast<BlockStmtNode*>(stmtBlock());

    return new ForLoopStmtNode(init, cond, iter, body, line);
}

StmtNode *lox::Parser::ifStatement()
{
    int line = peek()->GetLine();
    consume(TokenType::IF, "Expected 'if'.\n");
    consume(TokenType::LEFT_PAREN, "Expected '('.\n");
    ExpNode* cond = expression();
    consume(TokenType::RIGHT_PAREN, "Expected ')'.\n");

    auto trueBranch = stmtBlock();
    StmtNode* falseBranch = nullptr;
    if (match({TokenType::ELSE}))
        falseBranch = stmtBlock();

    return new IfStmtNode(cond, (BlockStmtNode*)trueBranch, (BlockStmtNode*)falseBranch, line);
}

StmtNode *lox::Parser::assignStatement()
{
    int line = peek()->GetLine();
    consume(TokenType::IDENTIFIER, "Expect ID..\n");
    auto id = previous()->GetLiteral();
    consume(TokenType::EQUAL, "Expect EQUAL.\n");
    auto exp = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after variable declaration.\n");
    return new AssignStmtNode(id, exp, line);
}

StmtNode *lox::Parser::exprStatement()
{
    int line = peek()->GetLine();
    ExpNode* val = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after value.");
    return new ExprStmtNode(val, line);
}

StmtNode *lox::Parser::printStatement()
{
    int line = peek()->GetLine();
    ExpNode* val = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after value.");
    return new PrintStmtNode(val, line);
}


ExpNode *lox::Parser::equality()
{
    int line = peek()->GetLine();
    ExpNode* exp = comparison();
    while( match({TokenType::BANG_EQUAL, TokenType::EQUAL_EQUAL}))
    {
        Token* op = previous();
        ExpNode* right = comparison();
        exp = BinaryExpNode::build(exp, op->GetType(), right, line);
    }
    return exp;
}



ExpNode *lox::Parser::logical()
{
    int line = peek()->GetLine();
    ExpNode* exp = equality();


    while(match({TokenType::AND, TokenType::OR}))
    {
        Token* op = previous();
        ExpNode* right = equality();
        exp = BinaryExpNode::build(exp, op->GetType(), right, line);
    }

    return exp;
}


ExpNode *lox::Parser::expression()
{
    return logical();
}


ExpNode *lox::Parser::comparison()
{
    int line = peek()->GetLine();
    ExpNode* exp = term();


    while(match({TokenType::GREATER, TokenType::GREATER_EQUAL, TokenType::LESS_EQUAL, TokenType::LESS,}))
    {
        Token* op = previous();
        ExpNode* right = term();
        exp = BinaryExpNode::build(exp, op->GetType(), right, line);
    }

    return exp;
}


ExpNode *lox::Parser::term()
{
    int line = peek()->GetLine();
    ExpNode* exp = factor();
    while(match({TokenType::MINUS, TokenType::PLUS}))
    {
        
        Token* op = previous();
        ExpNode* right = factor();
        exp = BinaryExpNode::build(exp, op->GetType(), right, line);
    }
    return exp;
}

ExpNode *lox::Parser::factor()
{
    int line = peek()->GetLine();
    ExpNode* exp = unary();
    while(match({TokenType::SLASH, TokenType::STAR}))
    {
        Token* op = previous();
        ExpNode* right = unary();
        exp = BinaryExpNode::build(exp, op->GetType(), right, line);
    }
    return exp;
}

ExpNode *lox::Parser::unary()
{
    int line = peek()->GetLine();
    if (match({TokenType::BANG, TokenType::MINUS})) {
      Token* op = previous();
      auto right = unary();
      return UnaryExpNode::build(op->GetType(), right, line);
    }

    return call();
}

ExpNode *lox::Parser::call()
{
    auto exp = primary();
    int line = peek()->GetLine();
    while (true) {
        if (match({TokenType::LEFT_PAREN}))
        {
            printf("call\n");
            auto idnode = static_cast<IDNode*>(exp);
            auto id = idnode->GetID();
            auto str = new StringLiteralNode(id, line);
            delete idnode;

            exp = finishCall(str);
        } else {
            break;
        }
    }
    
    return exp;
}

ExpNode *lox::Parser::finishCall(ExpNode *callee)
{
    auto line = peek()->GetLine();
    std::vector<ExpNode*> args;

    if (!check(TokenType::RIGHT_PAREN))
    {
        do {
            args.push_back(expression());
        } while(match({TokenType::COMMA}));
    } 
    assert(args.size() <= 255);
   
    auto paren_token = consume(TokenType::RIGHT_PAREN, "Expect ') after arguments.\n");
    return new CallExpNode(callee, paren_token, args, line);
}

ExpNode *lox::Parser::primary()
{
    int line = peek()->GetLine();
    if (match({TokenType::FALSE})) return new BoolLiteralNode(false, line);
    if (match({TokenType::TRUE})) return new BoolLiteralNode(true, line);
    if (match({TokenType::NIL})) return new NilLiteralNode(line);


    if (match({TokenType::STRING})) return new StringLiteralNode(previous()->GetLiteral(), line);
    if (match({TokenType::NUMBER})) return new NumLiteralNode(std::stod(previous()->GetLiteral()), line);
    if (match({TokenType::IDENTIFIER})) return new IDNode(previous()->GetLiteral(), line);

    if (match({TokenType::LEFT_PAREN}))
    {
        ExpNode* exp = expression();
        consume(TokenType::RIGHT_PAREN, "Expect ')' after expression.");
        return exp;
    }


    printf("%s\n", peek()->toString().c_str());
    assert(false);
}

bool lox::Parser::match(const std::vector<TokenType> &types)
{
    for (auto& type: types)
    {
        if (check(type))
        {
            advance();
            return true;
        }
    }

    return false;
}

bool lox::Parser::check(TokenType type)
{
    
    if (isAtEnd()) return false;
    return peek()->GetType() == type;
}

 Token* lox::Parser::advance()
{
    auto tok = m_Tokens[m_Loc];
    if (!isAtEnd())
        m_Loc++;
    return tok;
}

bool lox::Parser::isAtEnd()
{
    return m_Loc >= m_Tokens.size();
}

Token* lox::Parser::consume(TokenType type, const std::string &msg)
{
    if (check(type)) 
    {
        return advance();
    }
    printf("Parser::consume(%d) != %d.  %s\n", type, peek()->GetType(), msg.c_str());
    assert(false);
}

Token *lox::Parser::peek()
{
    assert(m_Loc >= 0 && m_Loc < m_Tokens.size());
    return m_Tokens[m_Loc];
}

Token *lox::Parser::peekAhead(int n)
{
    if (m_Loc+n >= m_Tokens.size())
        return nullptr;
    return m_Tokens[m_Loc+n];
}

Token *lox::Parser::previous()
{
    assert(m_Loc != 0);
    return m_Tokens[m_Loc-1];
}

