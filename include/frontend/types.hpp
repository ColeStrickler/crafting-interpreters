#ifndef LOX_TYPES_HPP
#define LOX_TYPES_HPP

#include <string>

namespace lox {

class LoxRuntimeType {
public:
    LoxRuntimeType() = default;
    virtual ~LoxRuntimeType() = default;

    virtual bool IsString() const = 0;
    virtual bool IsBool()   const = 0;
    virtual bool IsNumber() const = 0;
    virtual bool IsNil()    const = 0;
    virtual bool IsFunction() const = 0;
};

// --------------------------------------------

class LoxRuntimeString : public LoxRuntimeType {
public:
    explicit LoxRuntimeString(const std::string& val) : m_Val(val) {}

    ~LoxRuntimeString() override = default;

    bool IsString() const override { return true;  }
    bool IsBool()   const override { return false; }
    bool IsNumber() const override { return false; }
    bool IsNil()    const override { return false; }
    bool IsFunction() const override {return false; };

    const std::string& GetVal() const { return m_Val; }

private:
    std::string m_Val;
};

// --------------------------------------------

class LoxRuntimeNumber : public LoxRuntimeType {
public:
    explicit LoxRuntimeNumber(double val) : m_Val(val) {}

    ~LoxRuntimeNumber() override = default;

    bool IsString() const override { return false; }
    bool IsBool()   const override { return false; }
    bool IsNumber() const override { return true;  }
    bool IsNil()    const override { return false; }
    bool IsFunction() const override {return false; };

    double GetVal() const { return m_Val; }

private:
    double m_Val;
};

// --------------------------------------------

class LoxRuntimeBool : public LoxRuntimeType {
public:
    explicit LoxRuntimeBool(bool val) : m_Val(val) {}

    ~LoxRuntimeBool() override = default;

    bool IsString() const override { return false; }
    bool IsBool()   const override { return true;  }
    bool IsNumber() const override { return false; }
    bool IsNil()    const override { return false; }
    bool IsFunction() const override {return false; };

    bool GetVal() const { return m_Val; }

private:
    bool m_Val;
};

// --------------------------------------------

class LoxRuntimeNil : public LoxRuntimeType {
public:
    LoxRuntimeNil() = default;
    ~LoxRuntimeNil() override = default;

    bool IsString() const override { return false; }
    bool IsBool()   const override { return false; }
    bool IsNumber() const override { return false; }
    bool IsNil()    const override { return true;  }
    bool IsFunction() const override {return false; };
};


class LoxRuntimeFunction : public LoxRuntimeType 
{
public:
    LoxRuntimeFunction(ASTNode* functionBody) : m_Func(functionBody)
    {

    }
    ~LoxRuntimeFunction()
    {

    }
    bool IsFunction() const override {return true; };
    bool IsString() const override { return false; }
    bool IsBool()   const override { return false; }
    bool IsNumber() const override { return false; }
    bool IsNil()    const override { return false;  }
    std::string GetVal() const { return m_Val; }
    ASTNode* GetFunc() const { return m_Func; }
private:
    std::string m_Val;
    ASTNode* m_Func;
    
};



} // namespace lox

#endif
