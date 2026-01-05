#include "chunk.hpp"


static void AddImmediate(Chunk* chunk, uint8_t imm)
{
    chunk->m_Bytecode.push_back(imm);
    chunk->m_LineNums.push_back(chunk->m_LineNums[chunk->m_LineNums.size() - 1]);
}

// Higher level operators
void AddOpConst(Chunk *chunk, Value constant, int line)
{
    int constLoc = AddConstant(chunk, constant);
    AddOpCodeChunk(chunk, OpCode::OP_CONST, line);
    AddImmediate(chunk, constLoc);
}


void AddOpNegate(Chunk* chunk, int line)
{
    AddOpCodeChunk(chunk, OpCode::OP_NEGATE, line);
}

void AddOpReturn(Chunk* chunk, int line)
{
    AddOpCodeChunk(chunk, OpCode::OP_RETURN, line);
}

void AddOpPlus(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_ADD, line);
}


void AddOpMinus(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_SUBTRACT, line);
}

void AddOpMultiply(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_MULTIPLY, line);
}

void AddOpDivide(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_DIVIDE, line);
}


void AddOpNil(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_NIL, line);
}

void AddOpTrue(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_TRUE, line);
}

void AddOpFalse(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_FALSE, line);
}

void AddOpNot(Chunk* chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_NOT, line);
}

void AddOpEq(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_EQUAL, line);
}
void AddOpLt(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_LESS, line);
}

void AddOpGt(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_GREATER, line);
}

void AddOpAnd(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_AND, line);
}

void AddOpOr(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_OR, line);
}

void AddOpPrint(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_PRINT, line);
}

void AddOpPop(Chunk * chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_POP, line);
}

void AddOpDefineGlobal(Chunk *chunk, int line, int global)
{
    AddOpCodeChunk(chunk, OpCode::OP_DEFINE_GLOBAL, line);
    AddImmediate(chunk, static_cast<uint8_t>(global));
}

void AddOpGetGlobal(Chunk *chunk, int line, int varID)
{
    AddOpCodeChunk(chunk, OpCode::OP_GET_GLOBAL, line);
    AddImmediate(chunk, static_cast<uint8_t>(varID));
}

void AddOpSetGlobal(Chunk *chunk, int line, int varID)
{
    AddOpCodeChunk(chunk, OpCode::OP_SET_GLOBAL, line);
    AddImmediate(chunk, static_cast<uint8_t>(varID));
}

void AddOpGetLocal(Chunk *chunk, int line, int stackLoc)
{
    AddOpCodeChunk(chunk, OpCode::OP_GET_LOCAL, line);
    AddImmediate(chunk, static_cast<uint8_t>(stackLoc));
}

void AddOpSetLocal(Chunk *chunk, int line, int stackLoc)
{
  AddOpCodeChunk(chunk, OpCode::OP_SET_LOCAL, line);
  AddImmediate(chunk, static_cast<uint8_t>(stackLoc));
}

int AddOpJumpIfFalse(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_JUMP_IF_FALSE, line);
  AddImmediate(chunk, 0); // allows for 2^16 jump distance
  AddImmediate(chunk, 0);

  return chunk->m_Bytecode.size() - 2;
}

int AddOpJump(Chunk *chunk, int line)
{
  AddOpCodeChunk(chunk, OpCode::OP_JUMP, line);
  AddImmediate(chunk, 0); // allows for 2^16 jump distance
  AddImmediate(chunk, 0);

  return chunk->m_Bytecode.size() - 2;
}

void AddOpLoop(Chunk* chunk, int line, int loopStart) 
{
  AddOpCodeChunk(chunk, OpCode::OP_LOOP, line);

  int offset = chunk->m_Bytecode.size() - loopStart + 2;
  if (offset > UINT16_MAX) assert(false);

  AddImmediate(chunk, ((offset >> 8) & 0xff));
  AddImmediate(chunk, offset & 0xff);
}



void PatchJump(Chunk *chunk, int offset)
{
  int jump = chunk->m_Bytecode.size() - offset - 2;
  if (jump > UINT16_MAX) {
    printf("Too much code to jump over.");
    exit(-1);
  }

  chunk->m_Bytecode[offset] = (jump >> 8) & 0xff;
  chunk->m_Bytecode[offset+1] = jump & 0xff;
}

// Primitives

void ClearChunk(Chunk *chunk)
{
    chunk->m_Bytecode.clear();
    ClearValueArray(&chunk->m_Constants);
    chunk->m_LineNums.clear();
    chunk->m_OpCodeCount = 0;
}

void AddOpCodeChunk(Chunk *chunk, uint8_t opcode, int line)
{
    chunk->m_OpCodeCount++;
    chunk->m_Bytecode.push_back(opcode);
    chunk->m_LineNums.push_back(line);
}

int AddConstant(Chunk *chunk, Value val)
{
    AddValueArray(&chunk->m_Constants, val);
    return chunk->m_Constants.m_Values.size() - 1;
}

int MakeIdentifierConstant(Chunk* chunk, std::string name)
{
    return AddConstant(chunk, STRING_VAL(name));
}

void DisassembleChunk(Chunk *chunk, const std::string &name)
{
    printf("%s\n", name.c_str());

    for (int i = 0; i < chunk->m_Bytecode.size();)
    {
        i = DisassembleInst(chunk, i);
    }

}

int DisassembleInst(Chunk *chunk, int offset)
{
    printf("%04d ", offset);
     if (offset > 0 &&
        chunk->m_LineNums[offset] == chunk->m_LineNums[offset - 1]) {
        printf("   | ");
    } else {
        printf("%4d ", chunk->m_LineNums[offset]);
    }


  uint8_t instruction = chunk->m_Bytecode[offset];
  switch (instruction) {
    case OpCode::OP_RETURN:
      return d_SimpleInstruction("OP_RETURN", offset);
    case OpCode::OP_CONST:
      return d_ConstInstruction("OP_CONST", chunk, offset);
    case OpCode::OP_NEGATE:
      return d_SimpleInstruction("OP_NEGATE", offset);
    case OP_ADD:
      return d_SimpleInstruction("OP_ADD", offset);
    case OP_SUBTRACT:
      return d_SimpleInstruction("OP_SUBTRACT", offset);
    case OP_MULTIPLY:
      return d_SimpleInstruction("OP_MULTIPLY", offset);
    case OP_DIVIDE:
      return d_SimpleInstruction("OP_DIVIDE", offset);
    case OP_NIL:
      return d_SimpleInstruction("OP_NIL", offset);
    case OP_TRUE:
      return d_SimpleInstruction("OP_TRUE", offset);
    case OP_FALSE:
      return d_SimpleInstruction("OP_FALSE", offset);
    case OP_NOT:
       return d_SimpleInstruction("OP_NOT", offset);
    case OP_AND:
      return d_SimpleInstruction("OP_AND", offset);
    case OP_OR:
      return d_SimpleInstruction("OP_OR", offset);
    case OP_LESS:
      return d_SimpleInstruction("OP_LESS", offset);
    case OP_GREATER:
      return d_SimpleInstruction("OP_GREATER", offset);
    case OP_EQUAL:
      return d_SimpleInstruction("OP_EQUAL", offset);
    case OP_PRINT:
      return d_SimpleInstruction("OP_PRINT", offset);
    case OP_POP:
      return d_SimpleInstruction("OP_POP", offset);
    case OP_DEFINE_GLOBAL:
      return d_ConstInstruction("OP_DEFINE_GLOBAL", chunk, offset);
    case OP_GET_GLOBAL:
      return d_ConstInstruction("OP_GET_GLOBAL", chunk, offset);
    case OP_SET_GLOBAL:
      return d_ConstInstruction("OP_SET_GLOBAL", chunk, offset);
    case OP_GET_LOCAL:
      return d_ByteInstruction("OP_GET_LOCAL", chunk, offset);
    case OP_SET_LOCAL:
      return d_ByteInstruction("OP_SET_LOCAL", chunk, offset);
    case OP_JUMP:
      return d_JumpInstruction("OP_JUMP", 1, chunk, offset);
    case OP_JUMP_IF_FALSE:
      return d_JumpInstruction("OP_JUMP_IF_FALSE", 1, chunk, offset);
    case OP_LOOP:
      return d_JumpInstruction("OP_LOOP", -1, chunk, offset);
    default:
      printf("Unknown opcode %d\n", instruction);
      return offset + 1;
  }
}

int d_SimpleInstruction(const char *name, int offset)
{
  printf("%s\n", name);
  return offset + 1;
}

int d_ConstInstruction(const char *name, Chunk* chunk, int offset)
{
    uint8_t constant = chunk->m_Bytecode[offset + 1];
    printf("%s | %4d | '", name, constant);
    PrintValue(chunk->m_Constants.m_Values[constant]);
    printf("'\n");
    return offset + 2;;
}

int d_ByteInstruction(const char *name, Chunk *chunk, int offset)
{
  uint8_t slot = chunk->m_Bytecode[offset + 1];
  printf("%-16s %4d\n", name, slot);
  return offset + 2; 
}

int d_JumpInstruction(const char *name, int sign, Chunk *chunk, int offset)
{
  uint16_t jump = (uint16_t)(chunk->m_Bytecode[offset + 1] << 8);
  jump |= chunk->m_Bytecode[offset + 2];
  printf("%-16s %4d -> %d\n", name, offset,
         offset + 3 + sign * jump);
  return offset + 3;
}