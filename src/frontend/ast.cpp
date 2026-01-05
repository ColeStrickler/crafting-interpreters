#include "ast.hpp"

using namespace lox;



lox::VarDeclNode::VarDeclNode(const std::string &id, ExpNode *expr, int line) : m_ID(id), m_Exp(expr), StmtNode(line)
{
}


lox::BinaryExpNode::BinaryExpNode(ExpNode *left, TokenType op, ExpNode *right, int line): m_Left(left), m_Operator(op), m_Right(right), ExpNode(line)
{
}

lox::BinaryExpNode::~BinaryExpNode()
{
}

BinaryExpNode *lox::BinaryExpNode::build(ExpNode *left, TokenType op, ExpNode * right, int line)
{
    switch (op)
    {
        case TokenType::PLUS:           return new PlusNode(left, op, right, line);
        case TokenType::MINUS:          return new MinusNode(left, op, right, line);
        case TokenType::STAR:           return new MultNode(left, op, right, line);
        case TokenType::SLASH:          return new DivNode(left, op, right, line);
        case TokenType::BANG_EQUAL:     return new NEqNode(left, op, right, line);
        case TokenType::EQUAL_EQUAL:    return new EqNode(left, op, right, line);
        case TokenType::LESS:           return new LessNode(left, op, right, line);
        case TokenType::LESS_EQUAL:     return new LessEqNode(left, op, right, line);
        case TokenType::GREATER:        return new GreaterNode(left, op, right, line);
        case TokenType::GREATER_EQUAL:  return new GreaterEqNode(left, op, right, line);
        case TokenType::AND:            return new AndNode(left, op, right, line);
        case TokenType::OR:            return new OrNode(left, op, right, line);
        default:
        {
            printf("TokenType invalid! = %d\n", op);
            assert(false);
        }
    }
}



UnaryExpNode *lox::UnaryExpNode::build(TokenType op, ExpNode * right, int line)
{
    switch(op)
    {
        case TokenType::BANG: return new NotNode(op, right, line);
        case TokenType::MINUS: return new NegNode(op, right, line);
        default:
        {
            printf("TokenType invalid! = %d\n", op);
            assert(false);
        }
    }
}



lox::PlusNode::PlusNode(ExpNode *left, TokenType op, ExpNode * right, int line) : BinaryExpNode(left, op, right, line)
{
}

lox::PlusNode::~PlusNode()
{
}

lox::MultNode::MultNode(ExpNode *left, TokenType op, ExpNode * right, int line)  : BinaryExpNode(left, op, right, line)
{
}

lox::MultNode::~MultNode()
{
}

lox::MinusNode::MinusNode(ExpNode *left, TokenType op, ExpNode * right, int line)  : BinaryExpNode(left, op, right, line)
{
}

lox::MinusNode::~MinusNode()
{
}

lox::DivNode::DivNode(ExpNode *left, TokenType op, ExpNode * right, int line)  : BinaryExpNode(left, op, right, line)
{
}

lox::DivNode::~DivNode()
{
}

lox::LessNode::LessNode(ExpNode *left, TokenType op, ExpNode * right, int line)  : BinaryExpNode(left, op, right, line)
{
}

lox::LessNode::~LessNode()
{
}

lox::LessEqNode::LessEqNode(ExpNode *left, TokenType op, ExpNode * right, int line)  : BinaryExpNode(left, op, right, line)
{
}

lox::LessEqNode::~LessEqNode()
{
}

lox::GreaterEqNode::GreaterEqNode(ExpNode *left, TokenType op, ExpNode * right, int line)  : BinaryExpNode(left, op, right, line)
{
}

lox::GreaterEqNode::~GreaterEqNode()
{
}

lox::GreaterNode::GreaterNode(ExpNode *left, TokenType op, ExpNode * right, int line)  : BinaryExpNode(left, op, right, line)
{
}

lox::GreaterNode::~GreaterNode()
{
}



lox::UnaryExpNode::UnaryExpNode(TokenType op, ExpNode *right, int line) : m_Operator(op), m_Right(right), ExpNode(line)
{
}

lox::UnaryExpNode::~UnaryExpNode()
{
}



lox::NotNode::NotNode(TokenType op, ExpNode *right, int line)  : UnaryExpNode(op, right, line)
{
}

lox::NotNode::~NotNode()
{
}


lox::NegNode::NegNode(TokenType op, ExpNode *right, int line)  : UnaryExpNode(op, right, line)
{
}

lox::NegNode::~NegNode()
{
}


lox::ExpNode::ExpNode(int line) : ASTNode(line)
{
}

lox::ExpNode::~ExpNode()
{
}

lox::NEqNode::NEqNode(ExpNode *left, TokenType op, ExpNode *right, int line) : BinaryExpNode(left, op, right, line)
{
}

lox::NEqNode::~NEqNode()
{
}

lox::LiteralNode::LiteralNode(int line) : ExpNode(line)
{
}

lox::LiteralNode::~LiteralNode()
{
}


lox::BoolLiteralNode::BoolLiteralNode(bool literal, int line) : m_Literal(literal), LiteralNode(line)
{
}

lox::BoolLiteralNode::~BoolLiteralNode()
{
}

lox::NilLiteralNode::NilLiteralNode(int line) : LiteralNode(line)
{
}

lox::NilLiteralNode::~NilLiteralNode()
{
}


lox::NumLiteralNode::NumLiteralNode(double literal, int line) : m_Literal(literal), LiteralNode(line)
{
}

lox::NumLiteralNode::~NumLiteralNode()
{
}



lox::StringLiteralNode::StringLiteralNode(const std::string &literal, int line) : m_Literal(literal), LiteralNode(line)
{
}

lox::StringLiteralNode::~StringLiteralNode()
{
}

lox::EqNode::EqNode(ExpNode *left, TokenType op, ExpNode *right, int line) : BinaryExpNode(left, op, right, line)
{

}

lox::EqNode::~EqNode()
{
}


void lox::ProgramNode::AddChild(ASTNode *node)
{
    m_Children.push_back(node);
}



lox::PrintStmtNode::PrintStmtNode(ExpNode *myVal, int line) :  m_Val(myVal), StmtNode(line)
{
}

lox::PrintStmtNode::~PrintStmtNode()
{
}


lox::ExprStmtNode::ExprStmtNode(ExpNode *myVal, int line):  m_Val(myVal), StmtNode(line)
{
}

lox::ExprStmtNode::~ExprStmtNode()
{
}


lox::AssignStmtNode::AssignStmtNode(const std::string &id, ExpNode *expr, int line) : m_ID(id), m_Exp(expr), StmtNode(line)
{
}

lox::IDNode::IDNode(const std::string &id, int line) : m_ID(id), ExpNode(line)
{

}

lox::IDNode::~IDNode()
{
}


lox::IfStmtNode::IfStmtNode(ExpNode *conditional, BlockStmtNode *true_block, BlockStmtNode *false_block, int line) :
    m_Cond(conditional), m_TrueBlock(true_block), m_FalseBlock(false_block), StmtNode(line)
{
}

lox::IfStmtNode::~IfStmtNode()
{
    delete m_Cond;
    delete m_TrueBlock;
    delete m_FalseBlock;
}


lox::WhileStmtNode::WhileStmtNode(ExpNode *conditional, BlockStmtNode *true_block, int line) : StmtNode(line),  m_Cond(conditional), m_TrueBlock(true_block)
{
}

lox::WhileStmtNode::~WhileStmtNode()
{
    delete m_Cond;
    delete m_TrueBlock;
}



lox::ForLoopStmtNode::ForLoopStmtNode(StmtNode *init, ExpNode *cond, StmtNode *iterStmt, BlockStmtNode *body, int line)
   : m_Init(init), m_Cond(cond), m_Iter(iterStmt), m_Body(body), StmtNode(line)
{

}


lox::ForLoopStmtNode::~ForLoopStmtNode()
{
    delete m_Init;
    delete m_Cond;
    delete m_Iter;
    delete m_Body;
}


lox::CallExpNode::CallExpNode(ExpNode *callee, Token *rParenthesisToken, std::vector<ExpNode *> args, int line) :
    m_Args(args), m_rParenTok(rParenthesisToken), m_Callee(callee), ExpNode(line)
{
}

lox::CallExpNode::~CallExpNode()
{
}


lox::FunctionDeclNode::FunctionDeclNode(std::string name, std::vector<std::string> formalArgs, BlockStmtNode *body, int line)
        : m_Body(body), m_Name(name), m_Formals(formalArgs), StmtNode(line)
{
}

lox::FunctionDeclNode::~FunctionDeclNode()
{
}


lox::ClassDeclNode::ClassDeclNode(std::vector<FunctionDeclNode *> methods, int line): m_Methods(methods), StmtNode(line)
{
}

lox::ClassDeclNode::~ClassDeclNode()
{
}

lox::AndNode::AndNode(ExpNode *left, TokenType op, ExpNode *right, int line) : BinaryExpNode(left, op, right, line)
{
}

lox::AndNode::~AndNode()
{
}

lox::OrNode::OrNode(ExpNode *left, TokenType op, ExpNode *right, int line) : BinaryExpNode(left, op, right, line)
{
}

lox::OrNode::~OrNode()
{
}
