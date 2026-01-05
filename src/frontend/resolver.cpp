#include "resolver.hpp"
#include "ast.hpp"

lox::LoxResolverPass::LoxResolverPass()
{
}

lox::LoxResolverPass::~LoxResolverPass()
{
}

lox::LoxResolverPass *lox::LoxResolverPass::build(ProgramNode *prog)
{
    auto resolver = new LoxResolverPass();
    prog->VariableResolutionPass(resolver);
    return resolver;
}

void lox::LoxResolverPass::SetResolutionDistance(ASTNode *id_node, int distance)
{
    assert(m_ResDistance.find(id_node) == m_ResDistance.end()); // no reason for us to pass over same node twice here
    m_ResDistance.insert({id_node, distance});
}

int lox::LoxResolverPass::GetResolutionDistance(ASTNode *id_node)
{
    if(m_ResDistance.find(id_node) != m_ResDistance.end())
        return m_ResDistance.at(id_node);
    return -1;
}

void lox::LoxResolverPass::AddSymbol(const std::string &id)
{
    printf("add %s\n", id.c_str());
    m_SymTab.AddSymbolCurrentScope(id, new VarStateSymbol(id, new LoxRuntimeNil())); // we can just use nil because the type doesn't matter
}

int lox::LoxResolverPass::FindResolutionDistance(const std::string &id)
{
    return m_SymTab.FindDistance(id);
}

void lox::LoxResolverPass::NewScope()
{
    m_SymTab.NewScope();
}

void lox::LoxResolverPass::EndScope()
{
    m_SymTab.EndScope();
}


void lox::ProgramNode::VariableResolutionPass(LoxResolverPass *resolver)
{
    resolver->NewScope();
    for (auto& stmt: m_Children)
    {
        stmt->VariableResolutionPass(resolver);

    }
    
    resolver->EndScope();
}

void lox::BlockStmtNode::VariableResolutionPass(LoxResolverPass *resolver)
{
    resolver->NewScope();
    for (auto& c : m_Children)
    {
        
        c->VariableResolutionPass(resolver);
    }

    resolver->EndScope();
}


void lox::WhileStmtNode::VariableResolutionPass(LoxResolverPass *resolver)
{
    m_Cond->VariableResolutionPass(resolver);
    m_TrueBlock->VariableResolutionPass(resolver);
}


void lox::ForLoopStmtNode::VariableResolutionPass(LoxResolverPass *resolver)
{
    m_Init->VariableResolutionPass(resolver);
    m_Cond->VariableResolutionPass(resolver);
    m_Iter->VariableResolutionPass(resolver);
    m_Body->VariableResolutionPass(resolver);
}



void lox::IfStmtNode::VariableResolutionPass(LoxResolverPass *resolver)
{
     
    m_Cond->VariableResolutionPass(resolver);
    m_TrueBlock->VariableResolutionPass(resolver);
    if (m_FalseBlock != nullptr)
        m_FalseBlock->VariableResolutionPass(resolver);
   
}



void lox::ClassDeclNode::VariableResolutionPass(LoxResolverPass *resolver)
{
    assert(false); // eh, seems unproductive to implement in tree walker
}



void lox::UnaryExpNode::VariableResolutionPass(LoxResolverPass *resolver)
{
    m_Right->VariableResolutionPass(resolver);
}



void lox::FunctionDeclNode::VariableResolutionPass(LoxResolverPass *resolver)
{
    resolver->AddSymbol(m_Name);
   
    resolver->NewScope();
    for (auto& formal: m_Formals)
    {      
        resolver->AddSymbol(formal);
    }
    
    
    m_Body->VariableResolutionPass(resolver);
    
    resolver->EndScope();
}


void lox::VarDeclNode::VariableResolutionPass(LoxResolverPass *resolver)
{
    resolver->AddSymbol(m_ID);
    m_Exp->VariableResolutionPass(resolver);
}



void lox::AssignStmtNode::VariableResolutionPass(LoxResolverPass *resolver)
{
    int dist = resolver->FindResolutionDistance(m_ID);
    assert(dist != -1);
    resolver->SetResolutionDistance(this, dist);
    m_Exp->VariableResolutionPass(resolver);
}



void lox::ExprStmtNode::VariableResolutionPass(LoxResolverPass *resolver)
{
    
    m_Val->VariableResolutionPass(resolver);
    
}


void lox::PrintStmtNode::VariableResolutionPass(LoxResolverPass *resolver)
{
    m_Val->VariableResolutionPass(resolver);
}


void lox::CallExpNode::VariableResolutionPass(LoxResolverPass *resolver)
{ 
    
    m_Callee->VariableResolutionPass(resolver);
   // resolver->NewScope();
    for (auto& arg: m_Args)
        arg->VariableResolutionPass(resolver);     
    //resolver->EndScope();
}



void lox::BinaryExpNode::VariableResolutionPass(LoxResolverPass *resolver)
{
    
    m_Left->VariableResolutionPass(resolver);
    m_Right->VariableResolutionPass(resolver);
}



void lox::LiteralNode::VariableResolutionPass(LoxResolverPass *resolver)
{
    return;
}

void lox::IDNode::VariableResolutionPass(LoxResolverPass *resolver)
{
    
    int dist = resolver->FindResolutionDistance(m_ID);
    printf("here %s --> distance %d\n", m_ID.c_str(), dist);
    assert(dist != -1);
    resolver->SetResolutionDistance(this, dist);
}

