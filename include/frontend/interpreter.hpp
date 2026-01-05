#ifndef LOX_AST_INTERPRETER_HPP
#define LOX_AST_INTERPRETER_HPP

#include "ast.hpp"
#include "symbol_table.hpp"
#include "resolver.hpp"

namespace lox
{

class ASTInterpreter
{
public:
    static LoxRuntimeType* Run(ProgramNode* prog, LoxResolverPass* resolver);
    ASTInterpreter();
    ASTInterpreter(LoxResolverPass* resolver);
    ~ASTInterpreter();

    Symbol* ResolveVariable(ASTNode* varNode, const std::string& id);

    
private:
    LoxResolverPass* m_Resolver;
    SymbolTable m_SymTab;
    friend class lox::CallExpNode;
    friend class lox::FunctionDeclNode;
    friend class lox::ForLoopStmtNode;
    friend class lox::BlockStmtNode;
    friend class lox::ProgramNode;
    friend class lox::ASTNode;
    friend class lox::AssignStmtNode;
    friend class lox::VarDeclNode;
    friend class lox::IDNode;
    // maybe hold some state here.....
    

    

};


}








#endif