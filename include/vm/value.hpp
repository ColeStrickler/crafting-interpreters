#ifndef LOX_VALUE_HPP
#define LOX_VALUE_HPP

#include <vector>
#include <stdio.h>
#include <cassert>

#include "obj.hpp"

#define BOOL_VAL(value)   ((Value){VAL_BOOL, {.boolean = value}})
#define NIL_VAL           ((Value){VAL_NIL, {.number = 0}})
#define NUMBER_VAL(value) ((Value){VAL_NUMBER, {.number = value}})
#define OBJ_VAL(object)   ((Value){VAL_OBJ, {.obj = (Obj*)object}})
#define STRING_VAL(s)     (OBJ_VAL(new ObjString(s)))

#define AS_BOOL(value)          ((value).as.boolean)
#define AS_NUMBER(value)        ((value).as.number)
#define AS_OBJ(value)           ((value).as.obj)
#define AS_STRING(value)        ((ObjString*)AS_OBJ(value))
#define AS_CSTRING(value)       (((ObjString*)AS_OBJ(value))->GetString().c_str())
#define AS_FUNCTION(value)      ((ObjFunction*)AS_OBJ(value))

#define IS_BOOL(value)          ((value).type == VAL_BOOL)
#define IS_NIL(value)           ((value).type == VAL_NIL)
#define IS_NUMBER(value)        ((value).type == VAL_NUMBER)
#define IS_OBJ(value)           ((value).type == VAL_OBJ)
#define IS_STRING(value)        isObjType(value, OBJ_STRING)
#define IS_FUNCTION(value)      isObjType(value, OBJ_FUNCTION)

#define OBJ_TYPE(value) ((value).as.obj->GetType())


typedef enum {
    VAL_BOOL,
    VAL_NIL,
    VAL_NUMBER,
    VAL_OBJ
} ValueType;


typedef struct {
  ValueType type;
  union {
    bool boolean;
    double number;
    Obj* obj;
  } as; 
} Value;


typedef struct {
    std::vector<Value> m_Values;
} ValueArray;

static inline bool isObjType(Value value, ObjType type) {
  return IS_OBJ(value) && AS_OBJ(value)->GetType() == type;
}
void AddValueArray(ValueArray* varray, Value val);
void ClearValueArray(ValueArray* varray);
void PrintValue(Value value);
bool ValuesEqual(Value a, Value b);
void PrintObj(Value value);
#endif