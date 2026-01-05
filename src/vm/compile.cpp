#include "ast.hpp"
#include "vm.hpp"


void lox::ProgramNode::Compile(LoxVM *vm)
{
    for (auto& p : m_Children)
    {
        p->Compile(vm);
        
    }


    AddOpConst(vm->GetCompilingChunk(), NUMBER_VAL(0), m_Line);
    AddOpReturn(vm->GetCompilingChunk(), m_Line);
}

void lox::BlockStmtNode::Compile(LoxVM *vm)
{

    auto& cInfo = vm->m_CompileInfo;
    
    cInfo.BeginScope();

    for (auto& c : m_Children)
        c->Compile(vm);

    while(cInfo.GetLocalCount() > 0 && cInfo.GetLocal(cInfo.GetLocalCount()-1)->depth >= cInfo.GetScopeDepth())
    {
        cInfo.PopLocal();
        AddOpPop(vm->GetCompilingChunk(), m_Line);
    }

    cInfo.EndScope();
}

void lox::WhileStmtNode::Compile(LoxVM *vm)
{
    int loop_start = vm->GetCompilingChunk()->m_Bytecode.size();
    m_Cond->Compile(vm);
    int exitJump = AddOpJumpIfFalse(vm->GetCompilingChunk(), m_Line);
    m_TrueBlock->Compile(vm);
    m_TrueBlock->Compile(vm);


    AddOpLoop(vm->GetCompilingChunk(), m_Line, loop_start);
    PatchJump(vm->GetCompilingChunk(), exitJump);
}

void lox::ForLoopStmtNode::Compile(LoxVM *vm)
{





    m_Init->Compile(vm);
    int loop_start = vm->GetCompilingChunk()->m_Bytecode.size();
    m_Cond->Compile(vm);
    int end_loop_jump = AddOpJumpIfFalse(vm->GetCompilingChunk(), m_Line);

    m_Body->Compile(vm);
    m_Iter->Compile(vm);
    AddOpLoop(vm->GetCompilingChunk(), m_Line, loop_start);
    PatchJump(vm->GetCompilingChunk(), end_loop_jump);
}

void lox::IfStmtNode::Compile(LoxVM *vm)
{
    m_Cond->Compile(vm);
    int j1_loc = AddOpJumpIfFalse(vm->GetCompilingChunk(), m_Line);
    int j2_loc;
    m_TrueBlock->Compile(vm);
    if (m_FalseBlock != nullptr)
        j2_loc = AddOpJump(vm->GetCompilingChunk(), m_Line);
    PatchJump(vm->GetCompilingChunk(), j1_loc);
    if (m_FalseBlock != nullptr)
    {
        printf("false block\n");
        m_FalseBlock->Compile(vm);
        PatchJump(vm->GetCompilingChunk(), j2_loc);    
    }

}

void lox::UnaryExpNode::Compile(LoxVM *vm)
{
    assert(false); // not implemented
}

void lox::FunctionDeclNode::Compile(LoxVM *vm)
{
    assert(false); // not implemented    
}

void lox::ClassDeclNode::Compile(LoxVM *vm)
{
    assert(false); // not implemented
}

void lox::VarDeclNode::Compile(LoxVM *vm)
{

    if (m_Exp != nullptr)
        m_Exp->Compile(vm);
    else
        AddOpNil(vm->GetCompilingChunk(), m_Line);


    printf("VAR DECL %s\n", m_ID.c_str());
    if (vm->m_CompileInfo.GetScopeDepth() > 0)
    {
          for (int i = vm->m_CompileInfo.GetLocalCount() - 1; i >= 0; i--) {
            Local* local = vm->m_CompileInfo.GetLocal(i);
            if (local->depth != -1 && local->depth < vm->m_CompileInfo.GetScopeDepth()) {
                break; 
            }

            if (m_ID == local->name) {
                printf("%s defined twice in scope.\n", m_ID.c_str());
                exit(-1);
            }
        }
        printf("here\n");
        vm->m_CompileInfo.AddLocal(m_ID);   
        return;
    }
    

    int global = MakeIdentifierConstant(vm->GetCompilingChunk(), m_ID);
    AddOpDefineGlobal(vm->GetCompilingChunk(), m_Line, global); // change later
}

void lox::AssignStmtNode::Compile(LoxVM *vm)
{
    m_Exp->Compile(vm);



    int stackLoc = vm->m_CompileInfo.ResolveLocal(m_ID);
    if (stackLoc != -1)
    {
        AddOpSetLocal(vm->GetCompilingChunk(), m_Line, stackLoc);
        return;
    }
    


    /*
        Handle assignment to globals
    */
    int id = MakeIdentifierConstant(vm->GetCompilingChunk(), m_ID);
    AddOpSetGlobal(vm->GetCompilingChunk(), m_Line, id);

}


void lox::ExprStmtNode::Compile(LoxVM *vm)
{
    m_Val->Compile(vm);
    AddOpPop(vm->GetCompilingChunk(), m_Line); // need to get the generated val off the stack
}

void lox::PrintStmtNode::Compile(LoxVM *vm)
{
    m_Val->Compile(vm);
    AddOpPrint(vm->GetCompilingChunk(), m_Line);
}

void lox::CallExpNode::Compile(LoxVM *vm)
{
    assert(false); // not implemented
}

void lox::NotNode::Compile(LoxVM *vm)
{
    m_Right->Compile(vm);
    AddOpNot(vm->GetCompilingChunk(), m_Line);
}

void lox::NegNode::Compile(LoxVM *vm)
{
    m_Right->Compile(vm);
    AddOpNegate(vm->GetCompilingChunk(), m_Line);
}

void lox::BinaryExpNode::Compile(LoxVM *vm)
{
    m_Left->Compile(vm); m_Right->Compile(vm);
    switch(m_Operator)
    {
        case TokenType::AND: {
            AddOpAnd(vm->GetCompilingChunk(), m_Line);
            break;
        }
        case TokenType::OR: {
            AddOpOr(vm->GetCompilingChunk(), m_Line);
            break;
        }
        case TokenType::LESS: {
            AddOpLt(vm->GetCompilingChunk(), m_Line);
            break;
        }
        case TokenType::LESS_EQUAL: {
            AddOpLt(vm->GetCompilingChunk(), m_Line);
            m_Left->Compile(vm); m_Right->Compile(vm);
            AddOpEq(vm->GetCompilingChunk(), m_Line);
            AddOpOr(vm->GetCompilingChunk(), m_Line);
            break;
        }
        case TokenType::GREATER: {
            AddOpGt(vm->GetCompilingChunk(), m_Line);
            break;
        }
        case TokenType::GREATER_EQUAL: {
            AddOpGt(vm->GetCompilingChunk(), m_Line);
            m_Left->Compile(vm); m_Right->Compile(vm);
            AddOpEq(vm->GetCompilingChunk(), m_Line);
            AddOpOr(vm->GetCompilingChunk(), m_Line);
            break;
        }
        case TokenType::EQUAL_EQUAL: {
            AddOpEq(vm->GetCompilingChunk(), m_Line);
            break;
        }
        case TokenType::BANG_EQUAL: {
            AddOpEq(vm->GetCompilingChunk(), m_Line);
            AddOpNot(vm->GetCompilingChunk(), m_Line);
            break;
        }
        case TokenType::PLUS:  AddOpPlus(vm->GetCompilingChunk(), m_Line); break;
        case TokenType::MINUS: AddOpMinus(vm->GetCompilingChunk(), m_Line); break;
        case TokenType::STAR: AddOpMultiply(vm->GetCompilingChunk(), m_Line); break;
        case TokenType::SLASH: AddOpDivide(vm->GetCompilingChunk(), m_Line); break;
        default:
            assert(false);
    }
}

void lox::IDNode::Compile(LoxVM *vm)
{

    int stackLoc = vm->m_CompileInfo.ResolveLocal(m_ID);
    if (stackLoc != -1)
    {
        AddOpGetLocal(vm->GetCompilingChunk(), m_Line, stackLoc);
        return;
    }

    /*
        Global Variable
    */
    int id = MakeIdentifierConstant(vm->GetCompilingChunk(), m_ID);
    AddOpGetGlobal(vm->GetCompilingChunk(), m_Line, id);
}

void lox::BoolLiteralNode::Compile(LoxVM *vm)
{
    if (m_Literal)
        AddOpTrue(vm->GetCompilingChunk(), m_Line);
    else
        AddOpFalse(vm->GetCompilingChunk(), m_Line);
}


void lox::NilLiteralNode::Compile(LoxVM *vm)
{
    AddOpNil(vm->GetCompilingChunk(), m_Line);
}

void lox::NumLiteralNode::Compile(LoxVM *vm)
{
    AddOpConst(vm->GetCompilingChunk(), NUMBER_VAL(m_Literal), m_Line);
}

void lox::StringLiteralNode::Compile(LoxVM *vm)
{
    AddOpConst(vm->GetCompilingChunk(), OBJ_VAL(new ObjString(m_Literal)), m_Line);
}