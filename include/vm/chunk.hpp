#ifndef CHUNK_HPP
#define CHUNK_HPP

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <vector>
#include <string>

#include "value.hpp"


typedef enum {
    OP_CONST, // produce a particular constant
    OP_RETURN, // return from current function
    OP_NEGATE, // Negate top of stack
    OP_ADD,
    OP_SUBTRACT,
    OP_MULTIPLY,
    OP_DIVIDE,
    OP_NIL,
    OP_TRUE,
    OP_FALSE,
    OP_NOT,
    OP_EQUAL,
    OP_GREATER,
    OP_LESS,
    OP_AND,
    OP_OR,
    OP_PRINT,
    OP_POP,
    OP_DEFINE_GLOBAL,
    OP_GET_GLOBAL,
    OP_SET_GLOBAL,
    OP_GET_LOCAL,
    OP_SET_LOCAL,
    OP_JUMP_IF_FALSE,
    OP_JUMP,
    OP_LOOP
} OpCode;

typedef struct {
  std::vector<uint8_t> m_Bytecode;
  ValueArray m_Constants;
  std::vector<int> m_LineNums;
  int m_OpCodeCount;
} Chunk;



void AddOpConst(Chunk* chunk, Value constant, int line);
void AddOpNegate(Chunk* chunk, int line);
void AddOpReturn(Chunk* chunk, int line);
void AddOpPlus(Chunk* chunk, int line);
void AddOpMinus(Chunk* chunk, int line);
void AddOpMultiply(Chunk* chunk, int line);
void AddOpDivide(Chunk* chunk, int line);
void AddOpNil(Chunk *chunk, int line);
void AddOpTrue(Chunk *chunk, int line);
void AddOpFalse(Chunk *chunk, int line);
void AddOpNot(Chunk* chunk, int line);
void AddOpEq(Chunk* chunk, int line);
void AddOpGt(Chunk* chunk, int line);
void AddOpLt(Chunk* chunk, int line);
void AddOpAnd(Chunk* chunk, int line);
void AddOpOr(Chunk* chunk, int line);
void AddOpPrint(Chunk* chunk, int line);
void AddOpPop(Chunk* chunk, int line);
void AddOpDefineGlobal(Chunk* chunk, int line, int global);
void AddOpGetGlobal(Chunk* chunk, int line, int varID);
void AddOpSetGlobal(Chunk* chunk, int line, int varID);
void AddOpGetLocal(Chunk* chunk, int line, int stackLoc);
void AddOpSetLocal(Chunk* chunk, int line, int stackLoc);
int AddOpJumpIfFalse(Chunk* chunk, int line);
int AddOpJump(Chunk* chunk, int line);
void PatchJump(Chunk* chunk, int offset);
void AddOpLoop(Chunk* chunk, int line, int loopStart);

void ClearChunk(Chunk* chunk);
void AddOpCodeChunk(Chunk* chunk, uint8_t opcode, int line);
int AddConstant(Chunk* chunk, Value val);


int MakeIdentifierConstant(Chunk* chunk, std::string name);
void DisassembleChunk(Chunk* chunk, const std::string& name);
int DisassembleInst(Chunk* chunk, int offset);
int d_SimpleInstruction(const char* name, int offset);
int d_ConstInstruction(const char* name, Chunk* chunk, int offset);
int d_ByteInstruction(const char* name, Chunk* chunk, int offset);
int d_JumpInstruction(const char* name, int sign, Chunk* chunk, int offset);
#endif