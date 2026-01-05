#include "vm.hpp"

void initVM()
{
}

void freeVM()
{
}

LoxVM::LoxVM()
{
    ResetStack();
}

LoxVM::~LoxVM()
{
}

void LoxVM::RunFile(const std::string &file)
{
    std::string file_contents = FileToString(file);
    assert(file_contents.size() > 0);


    auto scanner = new lox::Scanner();
    scanner->scanTokens(file_contents);


    auto parser = new lox::Parser(scanner->GetTokens());
    auto prog = parser->Parse();
    assert(prog != nullptr);

    m_CompilingChunk = new Chunk;

    prog->Compile(this);

    Interpet(m_CompilingChunk);




}




InterpretResult LoxVM::Interpet(Chunk *chunk)
{
    m_Chunk = chunk;
    m_IP = m_Chunk->m_Bytecode.data();
    return run();
}

InterpretResult LoxVM::run()
{

  CallFrame frame = m_CallFrames[m_FrameCount-1];

#define READ_BYTE() (*frame.m_IP++)
#define READ_CONSTANT() (frame.m_Function->GetChunk()->m_Constants.m_Values[READ_BYTE()])
#define READ_SHORT() \
    (m_IP += 2, (uint16_t)((frame.m_IP[-2] << 8) | frame.m_IP[-1]))
#define READ_STRING() AS_STRING(READ_CONSTANT())
#define BINARY_ARITH_OP(op) \
    do { \
      if (!IS_NUMBER(PeekStack(0)) || !IS_NUMBER(PeekStack(1))) { \
        RuntimeError("Operands must be numbers."); \
        return InterpretResult::INTERPRET_RUNTIME_ERROR; \
      } \
      double b = AS_NUMBER(StackPop()); \
      double a = AS_NUMBER(StackPop()); \
      StackPush(NUMBER_VAL((a op b))); \
    } while (false) // allows a semicolon on the end

#define BINARY_LOGIC_OP(op) \
    do { \
      if (!IS_BOOL(PeekStack(0)) || !IS_BOOL(PeekStack(1))) { \
        RuntimeError("Operands must be numbers."); \
        return InterpretResult::INTERPRET_RUNTIME_ERROR; \
      } \
      bool b = AS_BOOL(StackPop()); \
      bool a = AS_BOOL(StackPop()); \
      StackPush(BOOL_VAL((a op b))); \
    } while (false) // allows a semicolon on the end

#define BINARY_COMPARE_OP(op) \
    do { \
      if (!IS_NUMBER(PeekStack(0)) || !IS_NUMBER(PeekStack(1))) { \
        RuntimeError("Operands must be numbers."); \
        return InterpretResult::INTERPRET_RUNTIME_ERROR; \
      } \
      double b = AS_NUMBER(StackPop()); \
      double a = AS_NUMBER(StackPop()); \
      StackPush(BOOL_VAL((a op b))); \
    } while (false) // allows a semicolon on the end





  for (;;) {
#ifdef DEBUG_TRACE_EXECUTION
    printf("STACK: [\t");
    // Start from the top of the stack
    int start = static_cast<int>(m_Stack.size()) - 1;
    // Ensure we don't go below 0
    int end = std::max(0, static_cast<int>(m_Stack.size()) - 5);

    for (int i = start; i >= end; --i) {
        PrintValue(m_Stack[i]);
        printf("\t");
    }
    printf("]\n");
    DisassembleInst(m_Chunk, (int)(m_IP - m_Chunk->m_Bytecode.data()));
#endif

    uint8_t instruction;
    switch (instruction = READ_BYTE()) {
     case OpCode::OP_CONST: {
        Value constant = READ_CONSTANT();
        StackPush(constant);
        break;
      }
      case OpCode::OP_NEGATE: {
        if (!CHECK_TYPE(PeekStack(0),ValueType::VAL_NUMBER))
        {
          RuntimeError("Operand must be a number.");
          return InterpretResult::INTERPRET_RUNTIME_ERROR;
        }
        StackPush(NUMBER_VAL(-AS_NUMBER(StackPop()))); break;
      }
      case OpCode::OP_RETURN: {
        printf("RET:\t");
        PrintValue(StackPop());
        printf("\n");
        return INTERPRET_OK;
      }
      case OpCode::OP_ADD: {
        if (IS_STRING(PeekStack(0)) && IS_STRING(PeekStack(1))) {
          ObjString* b = AS_STRING(StackPop());
          ObjString* a = AS_STRING(StackPop());
          ObjString* result = new ObjString(a->GetString() + b->GetString());
          StackPush(OBJ_VAL(result));
        } else if (IS_NUMBER(PeekStack(0)) && IS_NUMBER(PeekStack(1))) {
          double b = AS_NUMBER(StackPop());
          double a = AS_NUMBER(StackPop());
          StackPush(NUMBER_VAL(a + b));
        } else {
          RuntimeError(
              "Operands must be two numbers or two strings.");
          return INTERPRET_RUNTIME_ERROR;
        }
        break;
      }
      case OpCode::OP_SUBTRACT: {
         BINARY_ARITH_OP(-); break;
      }
      case OpCode::OP_MULTIPLY: {
         BINARY_ARITH_OP(*); break;
      }
      case OpCode::OP_DIVIDE: {
         BINARY_ARITH_OP(/); break;
      }
      case OpCode::OP_NIL: {
        StackPush(NIL_VAL); break;
      }
      case OpCode::OP_TRUE: {
        StackPush(BOOL_VAL(true)); break;
      }
      case OpCode::OP_FALSE: {
        StackPush(BOOL_VAL(false)); break;
      }
      case OpCode::OP_NOT: {
          if (!CHECK_TYPE(PeekStack(0), ValueType::VAL_BOOL)) {
            RuntimeError("Cannot apply OP_NOT to non boolean.");
            return InterpretResult::INTERPRET_RUNTIME_ERROR;
          }
          StackPush(BOOL_VAL((!(AS_BOOL(StackPop()))))); break;
      }
      case OpCode::OP_LESS: {
        BINARY_COMPARE_OP(<); break;
      }
      case OpCode::OP_GREATER: {
        BINARY_COMPARE_OP(>); break;
      }
      case OpCode::OP_EQUAL: {
        Value b = StackPop();
        Value a = StackPop();
        StackPush(BOOL_VAL(ValuesEqual(a, b)));
        break;
      }
      case OpCode::OP_OR: {
        BINARY_LOGIC_OP(||); break;
      }
      case OpCode::OP_AND: {
        BINARY_LOGIC_OP(&&); break;
      }
      case OpCode::OP_PRINT: {
        PrintValue(StackPop());
        printf("\n");
        break;
      }
      case OpCode::OP_POP: {
          StackPop(); break;
      }
      case OpCode::OP_DEFINE_GLOBAL: {
        ObjString* name = READ_STRING();
        DefineGlobal(name->GetString(), PeekStack(0)); // initialize with PeekStack()
        StackPop();
        break;
      }
      case OpCode::OP_GET_GLOBAL: {
        ObjString* id = READ_STRING();
        StackPush(GetGlobal(id->GetString()));
        break;
      }
      case OpCode::OP_SET_GLOBAL: {
        ObjString* id = READ_STRING();
        SetGlobal(id->GetString(), StackPop());
        break;
      }
      case OpCode::OP_GET_LOCAL: {
        uint8_t slot = READ_BYTE();
        StackPush(m_Stack[slot]);
        break;
      }
      case OpCode::OP_SET_LOCAL: {
        uint8_t slot = READ_BYTE();
        m_Stack[slot] = StackPop();
        break;
      }
      case OpCode::OP_JUMP_IF_FALSE: {
        uint16_t offset = READ_SHORT();
        Value val = StackPop();
        if (!IS_BOOL(val))
        {
          RuntimeError("Cannot do OP_JUMP_IF_FALSE on non-boolean.");
          return InterpretResult::INTERPRET_RUNTIME_ERROR;
        }
        
        if (!AS_BOOL(val)) m_IP += offset;
        break;
      }
      case OpCode::OP_JUMP: {
        uint16_t offset = READ_SHORT();
        m_IP += offset;
        break;
      }
      case OpCode::OP_LOOP: {
        uint16_t offset = READ_SHORT();
        m_IP -= offset;
        break;
      }
      default:
      {
          RuntimeError("Encountered unknown opcode.");
          return InterpretResult::INTERPRET_RUNTIME_ERROR;
      }
    }

  }

#undef READ_BYTE
#undef READ_CONSTNAT
#undef READ_SHORT
#undef BINARY_OP
#undef READ_STRING

  return InterpretResult::INTERPRET_OK;
}

Chunk *LoxVM::GetCompilingChunk()
{
    return m_CompileInfo.GetFunction()->GetChunk();
}

void LoxVM::DefineGlobal(std::string name, Value val)
{
    if(m_Globals.find(name) != m_Globals.end())
    {
      RuntimeError("Global variable %s already defined.", name.c_str());
      exit(-1);
    }
    m_Globals.emplace(std::make_pair(name, val));
}

Value LoxVM::GetGlobal(std::string id)
{
    if (m_Globals.find(id) == m_Globals.end())
    {
      RuntimeError("Global variable %s not defined.", id.c_str());
      exit(-1);
    }

    return m_Globals.at(id);
}

void LoxVM::SetGlobal(std::string id, Value val)
{

    /*
      Need to make sure we handle garbage collection of the old value eventually....
    */

    if (m_Globals.find(id) == m_Globals.end())
    {
      RuntimeError("Global variable %s not defined.", id.c_str());
      exit(-1);
    }


    m_Globals[id] = val;
}

void LoxVM::RuntimeError(const char *format, ...)
{
  va_list args;
  va_start(args, format);
  vfprintf(stderr, format, args);
  va_end(args);
  fputs("\n", stderr);

  size_t instruction = m_IP - m_Chunk->m_Bytecode.data() - 1;
  int line = m_Chunk->m_LineNums[instruction];
  fprintf(stderr, "[line %d] in script\n", line);
  ResetStack();
}

void LoxVM::ResetStack()
{
    m_Stack.clear();
    m_FrameCount = 0;
}

void LoxVM::StackPush(Value val)
{
    m_Stack.push_back(val);
    assert(m_Stack.size() <= STACK_MAX);
}

Value LoxVM::StackPop()
{
    assert(m_Stack.size() > 0);
    auto val = m_Stack.back();
    m_Stack.pop_back();
    return val;
}

Value LoxVM::PeekStack(int distance)
{
  assert(m_Stack.size() - 1 - distance >= 0);
  return m_Stack[m_Stack.size() - 1 - distance];
}

CompileInfo::CompileInfo() : m_ScopeDepth(0), m_LocalCount(0)
{
  
}

CompileInfo::~CompileInfo()
{
}

void CompileInfo::BeginScope()
{
  m_ScopeDepth++;
}

void CompileInfo::EndScope()
{
  m_ScopeDepth--;
  assert(m_ScopeDepth >= 0);
}

void CompileInfo::AddLocal(std::string name)
{
  assert(m_LocalCount < UINT8_MAX+1);
  auto* local = &m_Locals[m_LocalCount++];
  local->name = name; // store name of variable
  local->depth = m_ScopeDepth; // store depth of scope which owns variable
}

void CompileInfo::PopLocal()
{
  m_LocalCount--;
}

Local *CompileInfo::GetLocal(int idx)
{
    assert(idx >= 0 && idx <= UINT8_MAX+1);
    return &m_Locals[idx];
}

int CompileInfo::ResolveLocal(std::string id)
{

    for (int i = GetLocalCount()-1; i >= 0; i--)
    {
      auto local = GetLocal(i);
      if (local->name == id)
        return i;
    }

    return -1;
}
