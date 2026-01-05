#include "symbol_table.hpp"


lox::ScopeTable::ScopeTable()
{
}

lox::ScopeTable::~ScopeTable()
{
    for (auto& e: m_Symbols)
    {
        delete e.second;
    }
}

/*
    Returns false if symbol already exists
*/
bool lox::ScopeTable::InsertSymbol(const std::string &id, Symbol *sym)
{
    if (m_Symbols.find(id) != m_Symbols.end())
    {
        return false;
    }
    printf("insert %s\n", id.c_str());
    m_Symbols.insert({id, sym});
    return true;
}

lox::Symbol *lox::ScopeTable::SymbolLookupScope(const std::string &id)
{
    if (m_Symbols.find(id) != m_Symbols.end())
    {
        printf("id %s at 0x%x, 0x%x\n", id.c_str(), &m_Symbols[id], m_Symbols[id]);
        return m_Symbols[id];
    }
    
   // printf("not found\n");
    return nullptr;
}

lox::SymbolTable::SymbolTable() : m_CurrScope(nullptr), m_Head(nullptr)
{
}

lox::SymbolTable::~SymbolTable()
{
    while(m_CurrScope != nullptr)
    {
        auto nScope = m_CurrScope->next;
        delete m_CurrScope;
        m_CurrScope = nScope;
    }
}

void lox::SymbolTable::NewScope()
{
    printf("NEWSCOPE\n");
    auto newScope = new LinkedListNode<ScopeTable>(ScopeTable());
    if (m_CurrScope == nullptr)
        m_Head = newScope;

    newScope->next = m_CurrScope;
    m_CurrScope = newScope;
}


/*
    Can be used such that functions only have access to their own scope, and
    the global scope
*/
void lox::SymbolTable::NewScopePointToHead()
{
    auto newScope = new LinkedListNode<ScopeTable>(ScopeTable());
    if (m_Head == nullptr)
    {
        m_Head = newScope;
        m_CurrScope = newScope;
    }
    else
    {
        m_ScopeDisplacementStack.push(m_CurrScope);
        newScope->next = m_Head;
        m_CurrScope = newScope;
    }   
}

void lox::SymbolTable::EndScopePointToHead()
{
    assert(m_ScopeDisplacementStack.size());
    auto scope = m_ScopeDisplacementStack.top();
    m_ScopeDisplacementStack.pop();


    if (m_CurrScope != nullptr)
    {
        delete m_CurrScope;
    }

    m_CurrScope = scope;
}

/*
    We can also do something similar for object scope, where we route the pointers
    to object scope and the object scope to the global scope
*/


void lox::SymbolTable::EndScope()
{
    printf("ENDSCOPE\n");
    auto currScope = m_CurrScope;

    if (m_CurrScope == m_Head)
        m_Head == nullptr;

    if (currScope != nullptr)
    {
        m_CurrScope = currScope->next;
        delete currScope;
    }
}

bool lox::SymbolTable::AddSymbolCurrentScope(const std::string &id, Symbol *sym)
{
    assert(m_CurrScope != nullptr);
    auto& currScope = m_CurrScope->value;
    printf("INSERT %s\n", id.c_str());
    return currScope.InsertSymbol(id, sym);
}


/*
    Returns nullptr on failure
*/
lox::Symbol *lox::SymbolTable::SymbolLookup(const std::string &id)
{
    auto scope = m_CurrScope;
   // printf("Find %s\n", id.c_str());
    while(scope != nullptr)
    {
        auto sym = scope->value.SymbolLookupScope(id);
        if (sym != nullptr)
            return sym;
        scope = scope->next;
    }
   // printf("Could not find %s\n", id.c_str());
    return nullptr;
}

lox::Symbol *lox::SymbolTable::SymbolFindByDistance(const std::string& id, int distance)
{
    auto scope = m_CurrScope;
    int og = distance;
    while (distance > 0 && scope != nullptr) {
        scope = scope->next;
        distance--;
    }

    if (scope == nullptr)
        return nullptr;

    assert(distance == 0);

    auto symbol = scope->value.SymbolLookupScope(id);


    printf("Actual %d vs %d\n", FindDistance(id), og);
    assert(symbol != nullptr);

    return symbol;
}


int lox::SymbolTable::FindDistance(const std::string &id)
{
    int distance = 0; 
    auto scope = m_CurrScope;
    while(scope != nullptr)
    {
        if (scope->value.SymbolLookupScope(id) != nullptr)
        {
            return distance;
        }
        scope = scope->next;
        distance++;
    }
    //printf("%s\n", id.c_str());
    if (scope == nullptr)
        assert(false); // variable not declared
    return distance;
}

lox::Symbol* lox::CreateVarStateSymbol(const std::string& id, LoxRuntimeType *type)
{
    if (type->IsBool())
    {
        auto b = static_cast<LoxRuntimeBool*>(type);
        auto sym = new VarStateSymbol(id, new LoxRuntimeBool(b->GetVal()));
        return sym;
    }

    if (type->IsNil())
    {
        auto sym = new VarStateSymbol(id, new LoxRuntimeNil());
        return sym;
    }

    if (type->IsNumber())
    {
        auto b = static_cast<LoxRuntimeNumber*>(type);
        auto sym = new VarStateSymbol(id, new LoxRuntimeNumber(b->GetVal()));
        return sym;
    }

    if (type->IsString())
    {
        auto b = static_cast<LoxRuntimeString*>(type);
        auto sym = new VarStateSymbol(id, new LoxRuntimeString(b->GetVal()));
        return sym;
    }
    assert(false);
}

lox::Symbol *lox::CreateFunctionSymbol(const std::string &id, LoxRuntimeType *type)
{
    return new lox::FunctionSymbol(id, type);
}

lox::VarStateSymbol::VarStateSymbol(const std::string &id, LoxRuntimeType *type) : m_ID(id), m_Val(type)
{
}

lox::FunctionSymbol::FunctionSymbol(const std::string &id, LoxRuntimeType *type) : m_ID(id), m_Val(type)
{
}

lox::FunctionSymbol::~FunctionSymbol()
{
}
