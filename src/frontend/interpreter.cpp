#include "interpreter.hpp"

#include "types.hpp"
#include "ast.hpp"

using namespace lox;
/*
    Should probably add runtime errors
*/

lox::LoxRuntimeType *lox::ASTInterpreter::Run(ProgramNode *prog, LoxResolverPass* resolver)
{
    auto interpreter = new ASTInterpreter(resolver);
    return prog->Interpret(interpreter);
}

lox::ASTInterpreter::ASTInterpreter()
{
}

lox::ASTInterpreter::ASTInterpreter(LoxResolverPass *resolver) : m_Resolver(resolver)
{
}

lox::ASTInterpreter::~ASTInterpreter()
{
}

Symbol *lox::ASTInterpreter::ResolveVariable(ASTNode *varNode, const std::string &id)
{
    int dist = m_Resolver->GetResolutionDistance(varNode);
    assert(dist != -1);
    auto sym = m_SymTab.SymbolFindByDistance(id, dist);
    assert(sym != nullptr);
    return sym;
}

lox::LoxRuntimeType* lox::ProgramNode::Interpret(ASTInterpreter* interpreter)
{
    LoxRuntimeType* ret;
    // create global scope
    interpreter->m_SymTab.NewScope();

    for (int i = 0; i < m_Children.size(); i++)
    {
        auto& c = m_Children[i];
        ret = c->Interpret(interpreter);
        if (i < m_Children.size()-1)
            delete ret;
    }

    

   // assert(ret->IsNumber());

    auto retVal = static_cast<LoxRuntimeNumber*>(ret)->GetVal();
    interpreter->m_SymTab.EndScope();
    delete ret;
    return new LoxRuntimeNumber(retVal);
}



LoxRuntimeType *lox::ClassDeclNode::Interpret(ASTInterpreter *interpreter)
{
    assert(false); // eh, seems not productive to do this in tree walker

    return nullptr;
}



LoxRuntimeType *lox::FunctionDeclNode::Interpret(ASTInterpreter *interpreter)
{
    auto fnSym = CreateFunctionSymbol(m_Name, new LoxRuntimeFunction(this));
    interpreter->m_SymTab.AddSymbolCurrentScope(m_Name, fnSym);
    return new LoxRuntimeNil();
}

/*
    Caller can handle the memory of the arguments
*/
LoxRuntimeType *lox::FunctionDeclNode::Call(ASTInterpreter *interpreter, std::vector<LoxRuntimeType*> arguments)
{
    printf("CALL!\n");
    interpreter->m_SymTab.NewScope();
    

    assert (arguments.size() == m_Formals.size());
    for (int i = 0; i < arguments.size(); i++)
    {
        if(!interpreter->m_SymTab.AddSymbolCurrentScope(m_Formals[i], CreateVarStateSymbol(m_Formals[i], arguments[i])))
        {
            printf("PREV DECL\n");
            assert(false);
        }
        //printf("%s --> isString()=%d\n", m_Formals[i].c_str(), arguments[i]->IsString());

        printf("BIND %s\n", m_Formals[i].c_str());
    }

    auto ret = m_Body->Interpret(interpreter);
    interpreter->m_SymTab.EndScope();
    
    return ret;
}


/*
    Block statements will return the last value 
*/
LoxRuntimeType *lox::BlockStmtNode::Interpret(ASTInterpreter *interpreter)
{
    LoxRuntimeType* ret;
    interpreter->m_SymTab.NewScope();
    for (int i = 0; i < m_Children.size(); i++)
    {
        auto& c = m_Children[i];
        ret = c->Interpret(interpreter);
        if (i < m_Children.size()-1)
            delete ret;
    }
    interpreter->m_SymTab.EndScope();
    return ret;
}



LoxRuntimeType *lox::IfStmtNode::Interpret(ASTInterpreter *interpreter)
{
    LoxRuntimeType* cond = m_Cond->Interpret(interpreter);
    assert(cond->IsBool() || cond->IsNumber());

    bool condIsTrue = cond->IsBool() ? static_cast<LoxRuntimeBool*>(cond)->GetVal() : static_cast<LoxRuntimeNumber*>(cond)->GetVal() == 0.0f;
    delete cond;

    LoxRuntimeType* ret; // we return value of last statement in the taken block. this gives us sexy syntax

    if (condIsTrue)
    {
        ret = m_TrueBlock->Interpret(interpreter);
    }
    else
    {
        if (m_FalseBlock == nullptr)
            ret = new LoxRuntimeNil();
        else
            ret = m_FalseBlock->Interpret(interpreter);
    }


    return ret;
}



LoxRuntimeType *lox::WhileStmtNode::Interpret(ASTInterpreter *interpreter)
{
    
    while(true)
    {
        LoxRuntimeType* cond = m_Cond->Interpret(interpreter);
        bool condIsTrue = cond->IsBool() ? static_cast<LoxRuntimeBool*>(cond)->GetVal() : static_cast<LoxRuntimeNumber*>(cond)->GetVal() == 0.0f;
        delete cond;
        
        if (condIsTrue)
        {
            auto ret = m_TrueBlock->Interpret(interpreter);
            delete ret;
        }
        else
            break;
    }
    


    return new LoxRuntimeNil();
}


LoxRuntimeType *lox::ForLoopStmtNode::Interpret(ASTInterpreter *interpreter)
{
    interpreter->m_SymTab.NewScope();
    auto init = m_Init->Interpret(interpreter);

    while(true)
    {
        LoxRuntimeType* cond = m_Cond->Interpret(interpreter);
        assert(cond->IsBool() || cond->IsNumber());
        bool condIsTrue = cond->IsBool() ? static_cast<LoxRuntimeBool*>(cond)->GetVal() : static_cast<LoxRuntimeNumber*>(cond)->GetVal() == 0.0f;
        delete cond;
        
        if (condIsTrue)
        {
            auto ret = m_Body->Interpret(interpreter);
            delete ret;
        }
        else
            break;
        

        auto iter = m_Iter->Interpret(interpreter);
        delete iter;
    }


    delete init;
    interpreter->m_SymTab.EndScope();
    return new LoxRuntimeNil();
}



lox::LoxRuntimeType *lox::AssignStmtNode::Interpret(ASTInterpreter *interpreter)
{
    
    auto id = m_ID;
    auto sym = interpreter->ResolveVariable(this, id);
    assert(sym != nullptr); // replace with runtime error
    auto new_val = m_Exp->Interpret(interpreter); // this has to be called here. otherwise the later delete will cause errors in a = a*2
    
    auto var = static_cast<VarStateSymbol*>(sym);
    // checks on VarStateSymbol.. probably not best way to do this 
    assert(var->GetID() == id);
    auto old_val = var->GetValue();
    delete old_val;

    
    var->SetType(new_val);

    return new LoxRuntimeNil();
}



LoxRuntimeType *lox::VarDeclNode::Interpret(ASTInterpreter *interpreter)
{
    printf("vardecl! %s\n", m_ID.c_str());
    auto id = m_ID;
    auto exp = m_Exp->Interpret(interpreter);
    interpreter->m_SymTab.AddSymbolCurrentScope(id, CreateVarStateSymbol(id, exp));
    delete exp; // we currently just create a copy in the symbol table - this isn't ideal
    return new LoxRuntimeNil();
}



lox::LoxRuntimeType *lox::PrintStmtNode::Interpret(ASTInterpreter *interpreter)
{
    printf("print!\n");
    auto ret = m_Val->Interpret(interpreter);

    if (ret->IsNil())
    {
        printf("Nil\n");
    }
    else if (ret->IsBool())
    {
        auto retVal = static_cast<LoxRuntimeBool*>(ret)->GetVal();
        std::string x = retVal ? "True\n" : "False\n";
        printf(x.c_str());
    }
    else if (ret->IsNumber())
    {
        auto retVal = static_cast<LoxRuntimeNumber*>(ret)->GetVal();
        printf("%.6f\n", retVal);
    }
    else if (ret->IsString())
    {
        auto retVal = static_cast<LoxRuntimeString*>(ret)->GetVal() + "\n";
        printf(retVal.c_str());
    }
       
    delete ret;
    return new lox::LoxRuntimeNil();
}



lox::LoxRuntimeType *lox::ExprStmtNode::Interpret(ASTInterpreter *interpreter)
{
    auto ret = m_Val->Interpret(interpreter);
    return ret;
}



LoxRuntimeType *lox::CallExpNode::Interpret(ASTInterpreter *interpreter)
{
    printf("call!\n");
    auto fn = m_Callee->Interpret(interpreter);
    printf("fn\n");
    assert(fn->IsString());
    std::string fnName = static_cast<LoxRuntimeString*>(fn)->GetVal();


    auto type = interpreter->m_SymTab.SymbolLookup(fnName);
    
    assert(type != nullptr);
    assert(type->GetValue()->IsFunction());
    LoxRuntimeFunction* fnType = static_cast<LoxRuntimeFunction*>(type->GetValue());
    std::vector<LoxRuntimeType*> call_args;
    for (auto& arg : m_Args)
    {
        printf("binding arg\n");
        auto formal = arg->Interpret(interpreter);
        printf("here\n");
        call_args.push_back(formal);
    }


    auto fnLoc = static_cast<FunctionDeclNode*>(fnType->GetFunc());
    
    auto ret = fnLoc->Call(interpreter, call_args);

    for (auto& arg: call_args)
        delete arg;
    delete fn;

    return ret;
}



lox::LoxRuntimeType *lox::UnaryExpNode::Interpret(ASTInterpreter *interpreter)
{
    auto right = m_Right->Interpret(interpreter);
    switch(m_Operator) //  we can re-use the return type
    {
        case TokenType::BANG:
        {
            assert(right->IsBool());
            LoxRuntimeBool* r = static_cast<LoxRuntimeBool*>(right);
            bool retVal = !r->GetVal();
            auto ret = new LoxRuntimeBool(retVal);
            delete r; 
            return ret;
        }
        case TokenType::MINUS:
        {
            assert(right->IsNumber());
            LoxRuntimeNumber* r = static_cast<LoxRuntimeNumber*>(right);
            bool retVal = 0.0f - r->GetVal();
            auto ret = new LoxRuntimeNumber(retVal);
            delete r; 
            return ret;

        }
        default: // error
        {
            printf("lox::UnaryExpNode::Interpret() --> bad TokenType for UnaryExpNode %d\n", m_Operator);
            assert(false);
        }
    }

}


lox::LoxRuntimeType *lox::BinaryExpNode::Interpret(ASTInterpreter *interpreter)
{
    switch (m_Operator)
    {
        case TokenType::PLUS:
        case TokenType::MINUS:
        case TokenType::SLASH:
        case TokenType::STAR:
        {
            /*
            Handle arithmetic
            */

            auto left = m_Left->Interpret(interpreter);
            auto right = m_Right->Interpret(interpreter);
            assert(left->IsBool() || left->IsNumber()); // we type promote bools
            assert(right->IsBool() || right->IsNumber()); // we type promote bools
            
            LoxRuntimeNumber* ret;
            double lval;
            double rval;
            if (left->IsBool())
            {
                LoxRuntimeBool* l = static_cast<LoxRuntimeBool*>(left);
                lval = static_cast<double>(l->GetVal());
            }
            else
            {
                LoxRuntimeNumber* l = static_cast<LoxRuntimeNumber*>(left);
                lval = l->GetVal();
            }
            
            if (right->IsBool())
            {
                LoxRuntimeBool* r = static_cast<LoxRuntimeBool*>(right);
                rval = static_cast<double>(r->GetVal());
            }
            else
            {
                LoxRuntimeNumber* r = static_cast<LoxRuntimeNumber*>(right);
                rval = r->GetVal();
            }
            switch (m_Operator)
            {
                case TokenType::PLUS:
                {
                    auto ret = new LoxRuntimeNumber(lval+rval);
                    delete left;
                    delete right;
                    return ret;
                }
                case TokenType::MINUS:
                {
                    auto ret = new LoxRuntimeNumber(lval-rval);
                    delete left;
                    delete right;
                    return ret;
                }
                case TokenType::SLASH:
                {
                    assert(rval != 0.0f);
                    auto ret = new LoxRuntimeNumber(lval/rval);
                    delete left;
                    delete right;
                    return ret;
                }
                case TokenType::STAR:
                {
                    auto ret = new LoxRuntimeNumber(lval*rval);
                    delete left;
                    delete right;
                    return ret;
                }
                default:
                {
                    assert(false);
                }
            }

        }


        case TokenType::AND:
        case TokenType::OR:
        {
            /*
            Handle Boolean
            */

            auto left = m_Left->Interpret(interpreter);
            auto right = m_Right->Interpret(interpreter);
            assert(left->IsBool()); // we type promote bools
            assert(right->IsBool()); // we type promote bools
            
            LoxRuntimeBool* ret;
            bool lval = static_cast<LoxRuntimeBool*>(left)->GetVal();
            bool rval = static_cast<LoxRuntimeBool*>(right)->GetVal();
            delete left;
            delete right;
            return new LoxRuntimeBool( m_Operator == TokenType::AND ? lval && rval : lval || rval);
        }

        case TokenType::EQUAL_EQUAL:
        case TokenType::BANG_EQUAL:
        {
            /*
                Handle equality
            */
            auto left = m_Left->Interpret(interpreter);
            auto right = m_Right->Interpret(interpreter);
            if (left->IsBool() && right->IsBool())
            {
                LoxRuntimeBool* l = static_cast<LoxRuntimeBool*>(left);
                LoxRuntimeBool* r = static_cast<LoxRuntimeBool*>(right);

                bool lval = l->GetVal();
                bool rval = r->GetVal();
                delete l;
                delete r;
                return new LoxRuntimeBool(lval == rval);
            }
            else if (left->IsNil() && right->IsNil())
            {
                return new LoxRuntimeBool(true);
            }
            else if (left->IsNumber() && right->IsNumber())
            {
                LoxRuntimeNumber* l = static_cast<LoxRuntimeNumber*>(left);
                LoxRuntimeNumber* r = static_cast<LoxRuntimeNumber*>(right);

                double lval = l->GetVal();
                double rval = r->GetVal();
                delete l;
                delete r;
                return new LoxRuntimeBool(lval == rval);
            }
            else if (left->IsString() && right->IsString())
            {
                LoxRuntimeString* l = static_cast<LoxRuntimeString*>(left);
                LoxRuntimeString* r = static_cast<LoxRuntimeString*>(right);

                std::string lval = l->GetVal();
                std::string rval = r->GetVal();
                delete l;
                delete r;
                return new LoxRuntimeBool(lval == rval);
            }
            return new LoxRuntimeBool(false);
        }


        case TokenType::LESS:
        case TokenType::LESS_EQUAL:
        case TokenType::GREATER_EQUAL:
        case TokenType::GREATER:
        {
            /*
            Handle comparisons
            */
           
            auto left = m_Left->Interpret(interpreter);
            auto right = m_Right->Interpret(interpreter);
            assert(left->IsBool() || left->IsNumber()); // we type promote bools
            assert(right->IsBool() || right->IsNumber()); // we type promote bools
            
            LoxRuntimeNumber* ret;
            double lval;
            double rval;
            if (left->IsBool())
            {
                LoxRuntimeBool* l = static_cast<LoxRuntimeBool*>(left);
                lval = static_cast<double>(l->GetVal());
            }
            else
            {
                LoxRuntimeNumber* l = static_cast<LoxRuntimeNumber*>(left);
                lval = l->GetVal();
            }
            
            if (right->IsBool())
            {
                LoxRuntimeBool* r = static_cast<LoxRuntimeBool*>(right);
                rval = static_cast<double>(r->GetVal());
            }
            else
            {
                LoxRuntimeNumber* r = static_cast<LoxRuntimeNumber*>(right);
                rval = r->GetVal();
            }

            switch (m_Operator)
            {
                case TokenType::LESS:
                {
                    auto ret = new LoxRuntimeBool(lval<rval);
                    delete left;
                    delete right;
                    return ret;
                }
                case TokenType::LESS_EQUAL:
                {
                    auto ret = new LoxRuntimeBool(lval<=rval);
                    delete left;
                    delete right;
                    return ret;
                }
                case TokenType::GREATER_EQUAL:
                {
                    auto ret = new LoxRuntimeBool(lval>=rval);
                    delete left;
                    delete right;
                    return ret;
                }
                case TokenType::GREATER:
                {
                    auto ret = new LoxRuntimeBool(lval>rval);
                    delete left;
                    delete right;
                    return ret;
                }
                default:
                {
                    assert(false);
                }
            }



        }
        default:
        {
            assert(false) ;
        }
    }
}



lox::LoxRuntimeType *lox::BoolLiteralNode::Interpret(ASTInterpreter *interpreter)
{
    return new LoxRuntimeBool(m_Literal);
}



lox::LoxRuntimeType *lox::NilLiteralNode::Interpret(ASTInterpreter *interpreter)
{
    return new LoxRuntimeNil();
}



lox::LoxRuntimeType *lox::NumLiteralNode::Interpret(ASTInterpreter *interpreter)
{
    return new LoxRuntimeNumber(m_Literal);
}



lox::LoxRuntimeType *lox::StringLiteralNode::Interpret(ASTInterpreter *interpreter)
{
    return new LoxRuntimeString(m_Literal);
}



LoxRuntimeType *lox::IDNode::Interpret(ASTInterpreter *interpreter)
{
    printf("ID NODE %s\n", m_ID.c_str());
    auto sym = interpreter->ResolveVariable(this, m_ID);
    assert(sym != nullptr); // throw runtime error
    auto varState = static_cast<lox::VarStateSymbol*>(sym);
    auto type = varState->GetValue();

    if (type->IsBool())
    {
        auto b = static_cast<LoxRuntimeBool*>(type);
        return new LoxRuntimeBool(b->GetVal()); // more copying....
    }

    if (type->IsNil())
    {
        return new LoxRuntimeNil();
    }

    if (type->IsNumber())
    {
        auto b = static_cast<LoxRuntimeNumber*>(type);
        return new LoxRuntimeNumber(b->GetVal());
    }
    
    if (type->IsString())
    {
        auto b = static_cast<LoxRuntimeString*>(type);
        
        return new LoxRuntimeString(b->GetVal());
    }

    if (type->IsFunction())
    {
        auto b = static_cast<LoxRuntimeString*>(type);
        return new LoxRuntimeString(m_ID);
    }
}

