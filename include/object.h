#ifndef OBJECT_H
#define OBJECT_H

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>

enum ObjectType {
    INTEGER_OBJ,
    BOOLEAN_OBJ,
    STRING_OBJ,
    NULL_OBJ,
    RETURN_VALUE_OBJ,
    ERROR_OBJ,
    FUNCTION_OBJ,
    ARRAY_OBJ,
    HASH_OBJ
};

class Object {
public:
    virtual ~Object() = default;
    virtual ObjectType type() const = 0;
    virtual std::string inspect() const = 0;
};

class Integer : public Object {
public:
    long long value;
    
    Integer(long long v) : value(v) {}
    
    ObjectType type() const override {
        return INTEGER_OBJ;
    }
    
    std::string inspect() const override {
        return std::to_string(value);
    }
};

class Boolean : public Object {
public:
    bool value;
    
    Boolean(bool v) : value(v) {}
    
    ObjectType type() const override {
        return BOOLEAN_OBJ;
    }
    
    std::string inspect() const override {
        return value ? "true" : "false";
    }
};

class String : public Object {
public:
    std::string value;
    
    String(const std::string& v) : value(v) {}
    
    ObjectType type() const override {
        return STRING_OBJ;
    }
    
    std::string inspect() const override {
        return value;
    }
};

class Null : public Object {
public:
    ObjectType type() const override {
        return NULL_OBJ;
    }
    
    std::string inspect() const override {
        return "null";
    }
};

class ReturnValue : public Object {
public:
    std::unique_ptr<Object> value;
    
    ReturnValue(std::unique_ptr<Object> v) : value(std::move(v)) {}
    
    ObjectType type() const override {
        return RETURN_VALUE_OBJ;
    }
    
    std::string inspect() const override {
        return value->inspect();
    }
};

class Error : public Object {
public:
    std::string message;
    
    Error(const std::string& msg) : message(msg) {}
    
    ObjectType type() const override {
        return ERROR_OBJ;
    }
    
    std::string inspect() const override {
        return "ERROR: " + message;
    }
};

class Array : public Object {
public:
    std::vector<std::unique_ptr<Object>> elements;
    
    ObjectType type() const override {
        return ARRAY_OBJ;
    }
    
    std::string inspect() const override {
        std::string result = "[";
        for (size_t i = 0; i < elements.size(); ++i) {
            if (i > 0) result += ", ";
            result += elements[i]->inspect();
        }
        result += "]";
        return result;
    }
};

class Hash : public Object {
public:
    std::unordered_map<std::string, std::unique_ptr<Object>> pairs;
    
    ObjectType type() const override {
        return HASH_OBJ;
    }
    
    std::string inspect() const override {
        std::string result = "{";
        size_t i = 0;
        for (const auto& pair : pairs) {
            if (i > 0) result += ", ";
            result += pair.first + ": " + pair.second->inspect();
            i++;
        }
        result += "}";
        return result;
    }
};

#endif // OBJECT_H