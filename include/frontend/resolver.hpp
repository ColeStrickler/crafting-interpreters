#ifndef LOX_RESOLVER_PASS
#define LOX_RESOLVER_PASS

#include "symbol_table.hpp"


namespace lox
{

    class ProgramNode;
    class ASTNode;


class LoxResolverPass
{
public:
    LoxResolverPass();
    ~LoxResolverPass();

    static LoxResolverPass* build(ProgramNode* prog); 
    void SetResolutionDistance(ASTNode* id_node, int distance);
    int GetResolutionDistance(ASTNode* id_node);
    void AddSymbol(const std::string& id);
    int FindResolutionDistance(const std::string& id);
    
    void NewScope();
    void EndScope();

    void NewScopeToGlobal();
    void EndScopeToGlobal();



private:
    SymbolTable m_SymTab;
    std::unordered_map<ASTNode*, int> m_ResDistance;


};



};




#endif