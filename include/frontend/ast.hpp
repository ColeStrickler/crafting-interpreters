#ifndef LOX_AST_HPP
#define LOX_AST_HPP
#include "scanner.hpp"



class LoxVM;
namespace lox {

class ASTInterpreter;
class LoxRuntimeType;
class LoxResolverPass;


class ASTNode
{
public:
    explicit ASTNode(int line)
        : m_Line(line) {}
    ~ASTNode()
    {

    }
    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) = 0;
    virtual void VariableResolutionPass(LoxResolverPass* resolver) = 0;
    virtual void Compile(LoxVM* vm) = 0;


protected:
    int m_Line;
private:

};


class ProgramNode : public ASTNode
{
public:
    ProgramNode(int line) : ASTNode(line)
    {

    }
    ~ProgramNode()
    {
        
    }

    LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void VariableResolutionPass(LoxResolverPass* resolver) override; 
    void AddChild(ASTNode* node);



    void Compile(LoxVM* vm) override;
private:
    std::vector<ASTNode*> m_Children;
};

class StmtNode: public ASTNode
{
public:
    StmtNode(int line) : ASTNode(line) {}
    ~StmtNode()
    {

    }
    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) = 0;

private:

};




class BlockStmtNode: public  StmtNode
{
public:
    BlockStmtNode(int line) : StmtNode(line) {}
    ~BlockStmtNode()
    {

    }
    void AddChild(ASTNode* child) {m_Children.push_back(child);}
    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void VariableResolutionPass(LoxResolverPass* resolver) override;
    void Compile(LoxVM* vm) override;
private:
    std::vector<ASTNode*> m_Children;
};



class ExpNode: public ASTNode
{
public:
    ExpNode(int line);
    ~ExpNode();
    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) = 0;
private:

};


class WhileStmtNode: public StmtNode
{
public:
    WhileStmtNode(ExpNode* conditional, BlockStmtNode* true_block, int line);
    ~WhileStmtNode();
    LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void VariableResolutionPass(LoxResolverPass* resolver) override;


    void Compile(LoxVM* vm) override;
private:
    ExpNode* m_Cond;
    BlockStmtNode* m_TrueBlock;


};

class ForLoopStmtNode : public StmtNode
{
public:
    ForLoopStmtNode(StmtNode* init, ExpNode* cond, StmtNode* iterStmt, BlockStmtNode* body, int line);
    ~ForLoopStmtNode();
    LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void VariableResolutionPass(LoxResolverPass* resolver) override;
    

    void Compile(LoxVM* vm) override;
private:
    StmtNode* m_Init;
    ExpNode* m_Cond;
    StmtNode* m_Iter;
    BlockStmtNode* m_Body;
};


class IfStmtNode : public StmtNode
{
public:
    IfStmtNode(ExpNode* conditional, BlockStmtNode* true_block, BlockStmtNode* false_block, int line);
    ~IfStmtNode();
    LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void VariableResolutionPass(LoxResolverPass* resolver) override; 

    void Compile(LoxVM* vm) override;
private:
    ExpNode* m_Cond;
    BlockStmtNode* m_TrueBlock;
    BlockStmtNode* m_FalseBlock;
};



class UnaryExpNode : public ExpNode
{
public:
    UnaryExpNode(TokenType op, ExpNode* right, int line);
    ~UnaryExpNode();
    static UnaryExpNode* build(TokenType op, ExpNode* right, int line);
    LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void VariableResolutionPass(LoxResolverPass* resolver) override; 
    void Compile(LoxVM* vm) override;
protected:
    ExpNode* m_Right;
    TokenType m_Operator;
};





class FunctionDeclNode: public StmtNode
{
public:
    FunctionDeclNode(std::string name, std::vector<std::string> formalArgs, BlockStmtNode* body, int line);
    ~FunctionDeclNode();


    LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    LoxRuntimeType* Call(ASTInterpreter* interpreter, std::vector<LoxRuntimeType*> arguments);
    void VariableResolutionPass(LoxResolverPass* resolver) override; 
    void Compile(LoxVM* vm) override;
private:
    std::string m_Name;
    std::vector<std::string> m_Formals;
    BlockStmtNode* m_Body;
};

class ClassDeclNode : public StmtNode
{
public:
    ClassDeclNode(std::vector<FunctionDeclNode*> methods, int line);
    ~ClassDeclNode();

    LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void VariableResolutionPass(LoxResolverPass* resolver) override; 
    void Compile(LoxVM* vm) override;

private:
    std::vector<FunctionDeclNode*> m_Methods;

};


// For declaration
class VarDeclNode: public StmtNode
{
public:
    VarDeclNode(const std::string& id, ExpNode* expr, int line);
    ~VarDeclNode()
    {

    }
    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void VariableResolutionPass(LoxResolverPass* resolver) override;
    void Compile(LoxVM* vm) override;

private:
    std::string m_ID;
    ExpNode* m_Exp;
};

// 
class AssignStmtNode: public StmtNode
{
public:
    AssignStmtNode(const std::string& id, ExpNode* expr, int line);
    ~AssignStmtNode()
    {

    }
    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void VariableResolutionPass(LoxResolverPass* resolver) override;
    void Compile(LoxVM* vm) override;
private:
    std::string m_ID;
    ExpNode* m_Exp;
};





class ExprStmtNode: public StmtNode
{
public:
    ExprStmtNode(ExpNode* myVal, int line);
    ~ExprStmtNode();
    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void VariableResolutionPass(LoxResolverPass* resolver) override;
    void Compile(LoxVM* vm) override;
private:
    ExpNode* m_Val;
};

class PrintStmtNode: public StmtNode
{
public:
    PrintStmtNode(ExpNode* myVal, int line);
    ~PrintStmtNode();
    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void VariableResolutionPass(LoxResolverPass* resolver) override;
    void Compile(LoxVM* vm) override;
private:
    ExpNode* m_Val;
};



class CallExpNode: public ExpNode
{
public:
    CallExpNode(ExpNode* callee, Token* rParenthesisToken, std::vector<ExpNode*> args, int line);
    ~CallExpNode();
    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void VariableResolutionPass(LoxResolverPass* resolver) override;
    void Compile(LoxVM* vm) override;
private:
    ExpNode* m_Callee;
    Token* m_rParenTok;
    std::vector<ExpNode*> m_Args;
};


class NotNode : public UnaryExpNode
{
public:
    NotNode(TokenType op, ExpNode* right, int line);
    ~NotNode();
    void Compile(LoxVM* vm) override;
protected:

};

class NegNode : public UnaryExpNode
{
public:
    NegNode(TokenType op, ExpNode* right, int line);
    ~NegNode();
    void Compile(LoxVM* vm) override;
protected:

};


class BinaryExpNode: public ExpNode
{
public:
    BinaryExpNode(ExpNode* left, TokenType op, ExpNode* right, int line);
    ~BinaryExpNode();

    static BinaryExpNode* build(ExpNode* left, TokenType op, ExpNode* right, int line);
    LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void VariableResolutionPass(LoxResolverPass* resolver) override; 
    void Compile(LoxVM* vm) override;
protected:
    ExpNode* m_Left;
    ExpNode* m_Right;
    TokenType m_Operator;
};


class AndNode: public BinaryExpNode
{
public:
    AndNode(ExpNode* left, TokenType op, ExpNode* right, int line);
    ~AndNode();
protected:
};

class OrNode: public BinaryExpNode
{
public:
    OrNode(ExpNode* left, TokenType op, ExpNode* right, int line);
    ~OrNode();
protected:
};


class EqNode: public BinaryExpNode
{
public:
    EqNode(ExpNode* left, TokenType op, ExpNode* right, int line);
    ~EqNode();
protected:
};

class NEqNode: public BinaryExpNode
{
public:
    NEqNode(ExpNode* left, TokenType op, ExpNode* right, int line);
    ~NEqNode();
protected:
};



class PlusNode: public BinaryExpNode
{
public:
    PlusNode(ExpNode* left, TokenType op, ExpNode* right, int line);
    ~PlusNode();
protected:
};


class MultNode: public BinaryExpNode
{
public:
    MultNode(ExpNode* left, TokenType op, ExpNode* right, int line);
    ~MultNode();



protected:


};

class MinusNode: public BinaryExpNode
{
public:
    MinusNode(ExpNode* left, TokenType op, ExpNode* right, int line);
    ~MinusNode();



protected:


};


class DivNode: public BinaryExpNode
{
public:
    DivNode(ExpNode* left, TokenType op, ExpNode* right, int line);
    ~DivNode();



protected:


};


class LessNode: public BinaryExpNode
{
public:
    LessNode(ExpNode* left, TokenType op, ExpNode* right, int line);
    ~LessNode();



protected:
 
};


class LessEqNode: public BinaryExpNode
{
public:
    LessEqNode(ExpNode* left, TokenType op, ExpNode* right, int line);
    ~LessEqNode();



protected:
 
};


class GreaterEqNode: public BinaryExpNode
{
public:
    GreaterEqNode(ExpNode* left, TokenType op, ExpNode* right, int line);
    ~GreaterEqNode();



protected:
 
};

class GreaterNode: public BinaryExpNode
{
public:
    GreaterNode(ExpNode* left, TokenType op, ExpNode* right, int line);
    ~GreaterNode();

protected:
 
};










class LiteralNode: public ExpNode
{
public:
    LiteralNode(int line);
    ~LiteralNode();
    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) = 0;
    virtual void VariableResolutionPass(LoxResolverPass* resolver) override;
    
private:

};

class IDNode : public ExpNode
{
public:
    IDNode(const std::string& id, int line);
    ~IDNode();

    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void VariableResolutionPass(LoxResolverPass* resolver) override;
    void Compile(LoxVM* vm) override;
    
    std::string GetID() const {return m_ID;}
private:
    std::string m_ID;
};


class BoolLiteralNode: public LiteralNode
{
public:
    BoolLiteralNode(bool literal, int line);
    ~BoolLiteralNode();
    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void Compile(LoxVM* vm) override;
private:
    bool m_Literal;
};



class NilLiteralNode: public LiteralNode
{
public:
    NilLiteralNode(int line);
    ~NilLiteralNode();
    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void Compile(LoxVM* vm) override;
private:
};


class NumLiteralNode: public LiteralNode
{
public:
    NumLiteralNode(double literal, int line);
    ~NumLiteralNode();
    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void Compile(LoxVM* vm) override;
private:
    double m_Literal;
};



class StringLiteralNode: public LiteralNode
{
public:
    StringLiteralNode(const std::string& literal, int line);
    ~StringLiteralNode();
    virtual LoxRuntimeType* Interpret(ASTInterpreter* interpreter) override;
    void Compile(LoxVM* vm) override;
private:
    std::string m_Literal;
};






}


















#endif