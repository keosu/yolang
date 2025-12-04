#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
#include <memory>

// Forward declarations
class Node;
class Statement;
class Expression;

using NodePtr = std::unique_ptr<Node>;
using StatementPtr = std::unique_ptr<Statement>;
using ExpressionPtr = std::unique_ptr<Expression>;
using StatementList = std::vector<StatementPtr>;
using ExpressionList = std::vector<ExpressionPtr>;

// Base classes
class Node {
public:
    virtual ~Node() = default;
    virtual std::string tokenLiteral() const = 0;
    virtual std::string toString() const = 0;
};

class Statement : public Node {
public:
    virtual ~Statement() = default;
};

class Expression : public Node {
public:
    virtual ~Expression() = default;
};

// Expressions
class Identifier : public Expression {
public:
    std::string value;

    Identifier(const std::string& value) : value(value) {}

    std::string tokenLiteral() const override {
        return value;
    }

    std::string toString() const override {
        return value;
    }
};

class IntegerLiteral : public Expression {
public:
    long long value;

    IntegerLiteral(long long value) : value(value) {}

    std::string tokenLiteral() const override {
        return std::to_string(value);
    }

    std::string toString() const override {
        return std::to_string(value);
    }
};

class StringLiteral : public Expression {
public:
    std::string value;

    StringLiteral(const std::string& value) : value(value) {}

    std::string tokenLiteral() const override {
        return value;
    }

    std::string toString() const override {
        return "\"" + value + "\"";
    }
};

class BooleanLiteral : public Expression {
public:
    bool value;

    BooleanLiteral(bool value) : value(value) {}

    std::string tokenLiteral() const override {
        return value ? "true" : "false";
    }

    std::string toString() const override {
        return value ? "true" : "false";
    }
};

class PrefixExpression : public Expression {
public:
    std::string op;
    ExpressionPtr right;

    PrefixExpression(const std::string& op) : op(op) {}

    std::string tokenLiteral() const override {
        return op;
    }

    std::string toString() const override {
        if (right) {
            return "(" + op + right->toString() + ")";
        }
        return "(" + op + "null)";
    }
};

class InfixExpression : public Expression {
public:
    ExpressionPtr left;
    std::string op;
    ExpressionPtr right;

    InfixExpression(const std::string& op) : op(op) {}

    std::string tokenLiteral() const override {
        return op;
    }

    std::string toString() const override {
        if (left && right) {
            return "(" + left->toString() + " " + op + " " + right->toString() + ")";
        }
        return "(" + (left ? left->toString() : "null") + " " + op + " " + (right ? right->toString() : "null") + ")";
    }
};

class IfExpression : public Expression {
public:
    ExpressionPtr condition;
    StatementPtr consequence;
    StatementPtr alternative;

    std::string tokenLiteral() const override {
        return "if";
    }

    std::string toString() const override {
        std::string result = "if";
        if (condition) {
            result += condition->toString();
        }
        result += " ";
        if (consequence) {
            result += consequence->toString();
        }
        if (alternative) {
            result += " else " + alternative->toString();
        }
        return result;
    }
};

class WhileExpression : public Expression {
public:
    ExpressionPtr condition;
    StatementPtr body;

    std::string tokenLiteral() const override {
        return "while";
    }

    std::string toString() const override {
        std::string result = "while";
        if (condition) {
            result += condition->toString();
        }
        result += " ";
        if (body) {
            result += body->toString();
        }
        return result;
    }
};

class ForExpression : public Expression {
public:
    StatementPtr initializer;
    ExpressionPtr condition;
    ExpressionPtr increment;
    StatementPtr body;

    std::string tokenLiteral() const override {
        return "for";
    }

    std::string toString() const override {
        std::string result = "for(";
        if (initializer) {
            result += initializer->toString();
        }
        result += " ";
        if (condition) {
            result += condition->toString();
        }
        result += "; ";
        if (increment) {
            result += increment->toString();
        }
        result += ") ";
        if (body) {
            result += body->toString();
        }
        return result;
    }
};

class FunctionLiteral : public Expression {
public:
    std::vector<std::string> parameters;
    StatementPtr body;

    std::string tokenLiteral() const override {
        return "fn";
    }

    std::string toString() const override {
        std::string result = "fn(";
        for (size_t i = 0; i < parameters.size(); ++i) {
            if (i > 0) result += ", ";
            result += parameters[i];
        }
        result += ") ";
        if (body) {
            result += body->toString();
        } else {
            result += "{}";
        }
        return result;
    }
};

class CallExpression : public Expression {
public:
    ExpressionPtr function;
    ExpressionList arguments;

    std::string tokenLiteral() const override {
        return "call";
    }

    std::string toString() const override {
        std::string result = "";
        if (function) {
            result += function->toString();
        } else {
            result += "null";
        }
        result += "(";
        for (size_t i = 0; i < arguments.size(); ++i) {
            if (i > 0) result += ", ";
            if (arguments[i]) {
                result += arguments[i]->toString();
            } else {
                result += "null";
            }
        }
        result += ")";
        return result;
    }
};

class ArrayLiteral : public Expression {
public:
    ExpressionList elements;

    std::string tokenLiteral() const override {
        return "[";
    }

    std::string toString() const override {
        std::string result = "[";
        for (size_t i = 0; i < elements.size(); ++i) {
            if (i > 0) result += ", ";
            if (elements[i]) {
                result += elements[i]->toString();
            } else {
                result += "null";
            }
        }
        result += "]";
        return result;
    }
};

class HashLiteral : public Expression {
public:
    std::vector<std::pair<ExpressionPtr, ExpressionPtr>> pairs;

    std::string tokenLiteral() const override {
        return "{";
    }

    std::string toString() const override {
        std::string result = "{";
        size_t i = 0;
        for (const auto& pair : pairs) {
            if (i > 0) result += ", ";
            if (pair.first && pair.second) {
                result += pair.first->toString() + ": " + pair.second->toString();
            } else {
                result += "null: null";
            }
            i++;
        }
        result += "}";
        return result;
    }
};

// Statements
class ExpressionStatement : public Statement {
public:
    ExpressionPtr expression;

    std::string tokenLiteral() const override {
        if (expression) {
            return expression->tokenLiteral();
        }
        return "";
    }

    std::string toString() const override {
        if (expression) {
            return expression->toString() + ";";
        }
        return ";";
    }
};

class LetStatement : public Statement {
public:
    std::string name;
    ExpressionPtr value;

    std::string tokenLiteral() const override {
        return "let";
    }

    std::string toString() const override {
        std::string result = "let " + name + " = ";
        if (value) {
            result += value->toString();
        } else {
            result += "null";
        }
        result += ";";
        return result;
    }
};

class ReturnStatement : public Statement {
public:
    ExpressionPtr returnValue;

    std::string tokenLiteral() const override {
        return "return";
    }

    std::string toString() const override {
        std::string result = "return";
        if (returnValue) {
            result += " " + returnValue->toString();
        }
        result += ";";
        return result;
    }
};

class BlockStatement : public Statement {
public:
    StatementList statements;

    std::string tokenLiteral() const override {
        return "{";
    }

    std::string toString() const override {
        std::string result = "{";
        for (const auto& stmt : statements) {
            if (stmt) {
                result += stmt->toString();
            }
        }
        result += "}";
        return result;
    }
};

class Program : public Node {
public:
    StatementList statements;

    std::string tokenLiteral() const override {
        if (!statements.empty() && statements[0]) {
            return statements[0]->tokenLiteral();
        } else {
            return "";
        }
    }

    std::string toString() const override {
        std::string result;
        for (const auto& stmt : statements) {
            if (stmt) {
                result += stmt->toString();
            }
        }
        return result;
    }
};

#endif // AST_H