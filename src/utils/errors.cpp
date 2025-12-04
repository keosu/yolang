#include "errors.h"
#include "logger.h"
#include <iostream>

YolangError::YolangError(ErrorType t, const std::string& msg, 
                         size_t line, size_t col, const std::string& filename)
    : type(t), message(msg), location(line, col, filename) {}

YolangError::YolangError(ErrorType t, const std::string& msg, const SourceLocation& loc)
    : type(t), message(msg), location(loc) {}

std::string YolangError::typeToString() const {
    switch (type) {
        case ErrorType::LEXER_ERROR: return "Lexer Error";
        case ErrorType::PARSER_ERROR: return "Parser Error";
        case ErrorType::COMPILER_ERROR: return "Compiler Error";
        case ErrorType::RUNTIME_ERROR: return "Runtime Error";
        case ErrorType::TYPE_ERROR: return "Type Error";
        default: return "Unknown Error";
    }
}

std::string YolangError::format() const {
    std::stringstream ss;
    ss << typeToString() << " at " << location.filename 
       << ":" << location.line << ":" << location.column 
       << ": " << message;
    return ss.str();
}

void ErrorReporter::reportError(const YolangError& error) {
    errors.push_back(error);
    LOG_ERROR("{}", error.format());
}

void ErrorReporter::reportWarning(const std::string& message, const SourceLocation& location) {
    std::stringstream ss;
    ss << "Warning at " << location.filename 
       << ":" << location.line << ":" << location.column 
       << ": " << message;
    LOG_WARN("{}", ss.str());
}

void ErrorReporter::clear() {
    errors.clear();
}

void ErrorReporter::printErrors() const {
    for (const auto& error : errors) {
        std::cerr << error.format() << std::endl;
    }
}

