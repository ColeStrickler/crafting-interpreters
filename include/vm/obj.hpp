#ifndef LOX_OBJ_HPP
#define LOX_OBJ_HPP

#include <string>





typedef enum {
    OBJ_STRING,
    OBJ_FUNCTION
} ObjType;

class Obj
{
public:
    Obj(ObjType type) : m_Type(type)
    {

    }
    ~Obj() {}

    ObjType GetType() {return m_Type;}
    bool isString() {return m_Type == ObjType::OBJ_STRING;}

protected:
    ObjType m_Type;

private:


};





class ObjString : public Obj
{
public:
    ObjString(std::string str) : m_String(str), Obj(ObjType::OBJ_STRING)
    {

    }

    ~ObjString()
    {

    }
    ObjString* operator+(const ObjString& other) const
    {
        return new ObjString(m_String + other.m_String);
    }

    std::string GetString() {return m_String; };

private:
    std::string m_String;


};

typedef enum {
  TYPE_FUNCTION,
  TYPE_SCRIPT
} FunctionType;

class ObjFunction: public Obj
{
public:
    ObjFunction() : Obj(ObjType::OBJ_FUNCTION)
    {

    }
    ~ObjFunction()
    {
        delete m_Chunk;
    }
    void PrintFunction() 
    {
        printf("<fn %s>", m_FuncName.c_str());
    }

    Chunk* GetChunk() {return m_Chunk;}

private:
    std::string m_FuncName;
    Chunk* m_Chunk;
    int m_Arity; // # of parameters
};







#endif