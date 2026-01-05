#include "value.hpp"

void AddValueArray(ValueArray *varray, Value val)
{
    varray->m_Values.push_back(val);
}

void ClearValueArray(ValueArray *varray)
{
    varray->m_Values.clear();
}

void PrintValue(Value value)
{
    switch(value.type)
    {
        case ValueType::VAL_BOOL: printf("%d", value.as.boolean); break;
        case ValueType::VAL_NIL: printf("nil"); break;
        case ValueType::VAL_NUMBER: printf("%g", value.as.number); break;
        case ValueType::VAL_OBJ: PrintObj(value); break;
    }
    
}

void PrintObj(Value value)
{
  switch(OBJ_TYPE(value))
  {
    case ObjType::OBJ_STRING: printf("%s", AS_CSTRING(value)); break;
  }
}

bool ValuesEqual(Value a, Value b) {
  if (a.type != b.type) return false;
  switch (a.type) {
    case ValueType::VAL_BOOL:   return AS_BOOL(a) == AS_BOOL(b);
    case ValueType::VAL_NIL:    return true;
    case ValueType::VAL_NUMBER: return AS_NUMBER(a) == AS_NUMBER(b);
    case ValueType::VAL_OBJ: {
      assert(OBJ_TYPE(a) == OBJ_TYPE(b));
      switch(OBJ_TYPE(a))
      {
        case ObjType::OBJ_STRING: {
          return AS_STRING(a)->GetString() == AS_STRING(b)->GetString();
        }
      }

    }
    default:         return false; // Unreachable.
  }
}