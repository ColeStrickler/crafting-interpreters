#ifndef LOX_VM_HPP
#define LOX_VM_HPP

#include <cassert>
#include <stdarg.h>

#include "chunk.hpp"
#include "scanner.hpp"
#include "parser.hpp"
#include "util.hpp"


typedef enum {
  INTERPRET_OK,
  INTERPRET_COMPILE_ERROR,
  INTERPRET_RUNTIME_ERROR
} InterpretResult;


typedef enum {
    SYNTAX_ERROR,
    PARSE_ERROR,
} CompileResult;

typedef struct {
  std::string name; // maybe can be a string?
  int depth;
} Local;


class CompileInfo {
public:
    CompileInfo();
    ~CompileInfo();

    void BeginScope();
    void EndScope();
    void AddLocal(std::string name);
    void PopLocal();
    Local* GetLocal(int idx);
    int ResolveLocal(std::string id);

    int GetScopeDepth() const  {return m_ScopeDepth;}
    int GetLocalCount() const {return m_LocalCount;}
    void SetFunction(ObjFunction* function) {m_Function = function;}
    ObjFunction* GetFunction() { return m_Function;}
private:
    ObjFunction*  m_Function;
    Local m_Locals[UINT8_MAX + 1];
    int m_LocalCount;
    int m_ScopeDepth;
};


class CallFrame {
public:
    // Constructor
    CallFrame(ObjFunction* function, uint8_t* ip, Value* slots)
        : m_Function(function), m_IP(ip), m_Slots(slots) {}

    CallFrame() : m_Function(nullptr), m_IP(nullptr), m_Slots(nullptr)
    {
        
    }

    // Destructor
    ~CallFrame() = default;

    // Const getters
    ObjFunction* function() const { return m_Function; }
    uint8_t* ip() const { return m_IP; }
    Value* slots() const { return m_Slots; }
    ObjFunction* m_Function;
    uint8_t* m_IP;
    Value* m_Slots;
private:

};


#define UINT8_COUNT (UINT8_MAX+1)

#define CHECK_TYPE(value, vtype) (value.type == vtype)
#define FRAMES_MAX 64
#define STACK_MAX (FRAMES_MAX * UINT8_COUNT)

class LoxVM
{
public:
    LoxVM();
    ~LoxVM();



    void RunFile(const std::string& file);
    


    CompileResult Compile(lox::ProgramNode* prog);
    InterpretResult Interpet(Chunk* chunk);
    InterpretResult run();
    
    Chunk* GetCompilingChunk();


    void DefineGlobal(std::string name, Value val);
    Value GetGlobal(std::string id);
    void SetGlobal(std::string id, Value val);
    
    CompileInfo m_CompileInfo;
private:
    CallFrame m_CallFrames[FRAMES_MAX];
    std::unordered_map<std::string, Value> m_Globals;


    void RuntimeError(const char* format, ...);
    
    void ResetStack();
    void StackPush(Value val);
    Value StackPop();


    
    Value PeekStack(int distance);

    std::vector<Value> m_Stack;
    Chunk*  m_CompilingChunk;
    Chunk* m_Chunk;
    uint8_t* m_IP;
    std::vector<Chunk*> m_Chunks;
    int m_FrameCount;
};




#endif