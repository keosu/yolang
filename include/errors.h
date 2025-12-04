#ifndef ERRORS_H
#define ERRORS_H

#include <string>
#include <vector>
#include <memory>
#include <sstream>

enum class ErrorType {
    LEXER_ERROR,
    PARSER_ERROR,
    COMPILER_ERROR,
    RUNTIME_ERROR,
    TYPE_ERROR
};

struct SourceLocation {
    size_t line;
    size_t column;
    std::string filename;
    
    SourceLocation() : line(0), column(0), filename("<unknown>") {}
    SourceLocation(size_t l, size_t c, const std::string& f = "<unknown>") 
        : line(l), column(c), filename(f) {}
};

class YolangError {
public:
    ErrorType type;
    std::string message;
    SourceLocation location;
    
    YolangError(ErrorType t, const std::string& msg, 
                size_t line = 0, size_t col = 0, 
                const std::string& filename = "<unknown>");
    
    YolangError(ErrorType t, const std::string& msg, 
                const SourceLocation& loc);
    
    std::string format() const;
    std::string typeToString() const;
};

class ErrorReporter {
public:
    void reportError(const YolangError& error);
    void reportWarning(const std::string& message, const SourceLocation& location = SourceLocation());
    bool hasErrors() const { return !errors.empty(); }
    const std::vector<YolangError>& getErrors() const { return errors; }
    size_t errorCount() const { return errors.size(); }
    void clear();
    void printErrors() const;
    
private:
    std::vector<YolangError> errors;
};

#endif // ERRORS_H

