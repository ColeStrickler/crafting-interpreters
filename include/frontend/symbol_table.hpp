#ifndef LOX_SYMTAB_HPP
#define LOX_SYMTAB_HPP
#include <unordered_map>
#include <string>
#include <cassert>
#include <stack>

#include "ast.hpp"
#include "types.hpp"
#include "scanner.hpp"


namespace lox
{

class ASTNode; 

enum TokenType;

class Symbol
{
public:
    Symbol() {}
    ~Symbol(){}

    virtual LoxRuntimeType* GetValue() const = 0;
private:

};




class VarStateSymbol : public Symbol
{
public:
    VarStateSymbol(const std::string& id, LoxRuntimeType* type);
    ~VarStateSymbol();

    LoxRuntimeType* GetValue() const override {return m_Val;};
    void SetType(LoxRuntimeType* newVal) {m_Val = newVal;}
    std::string GetID() const {return m_ID; };
private:
    LoxRuntimeType* m_Val;
    std::string m_ID;
};


class FunctionSymbol : public Symbol
{
public:
    FunctionSymbol(const std::string& id, LoxRuntimeType* type);
    ~FunctionSymbol();

    LoxRuntimeType* GetValue() const override {return m_Val;};
    void SetType(LoxRuntimeType* newVal) {m_Val = newVal;}
    std::string GetID() const {return m_ID; };
private:
    LoxRuntimeType* m_Val;
    std::string m_ID;
};



Symbol* CreateVarStateSymbol(const std::string& id, LoxRuntimeType* type);
Symbol* CreateFunctionSymbol(const std::string& id, LoxRuntimeType* type);


class ScopeTable
{
public:
    ScopeTable();
    ~ScopeTable();

    bool InsertSymbol(const std::string &id, Symbol *sym);
    Symbol* SymbolLookupScope(const std::string& id);
private:
    std::unordered_map<std::string, Symbol*> m_Symbols;

};

template <typename T>
struct LinkedListNode {
    T value;
    LinkedListNode<T>* next;
    LinkedListNode(const T& v) : value(v), next(nullptr) {}

};

class SymbolTable
{
public:
    SymbolTable();
    ~SymbolTable();


    void NewScope();
    void NewScopePointToHead();
    void EndScopePointToHead();
    void EndScope();
    bool AddSymbolCurrentScope(const std::string& id, Symbol* sym);
    Symbol* SymbolLookup(const std::string& id);
    Symbol* SymbolFindByDistance(const std::string& id, int distance);
    int FindDistance(const std::string& id);


private:
    LinkedListNode<ScopeTable>* m_Head;
    LinkedListNode<ScopeTable>* m_CurrScope;
    std::stack<LinkedListNode<ScopeTable>*> m_ScopeDisplacementStack;
    

};


};



#endif