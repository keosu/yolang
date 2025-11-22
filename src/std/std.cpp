#include "std.h"
#include <iostream>
#include <string>

StandardLibrary::StandardLibrary() {
    // Register built-in functions
    registerFunction("print", [](const std::vector<std::unique_ptr<Object>>& args) {
        for (size_t i = 0; i < args.size(); ++i) {
            if (i > 0) std::cout << " ";
            if (args[i]) {
                std::cout << args[i]->inspect();
            } else {
                std::cout << "null";
            }
        }
        std::cout << std::endl;
        return std::make_unique<Null>();
    });
    
    registerFunction("input", [](const std::vector<std::unique_ptr<Object>>& args) {
        if (!args.empty() && args[0]) {
            std::cout << args[0]->inspect();
        }
        std::string line;
        std::getline(std::cin, line);
        return std::make_unique<String>(line);
    });
    
    registerFunction("len", [](const std::vector<std::unique_ptr<Object>>& args) -> std::unique_ptr<Object> {
        if (args.empty()) {
            return std::make_unique<Error>("len() takes exactly one argument");
        }
        
        if (!args[0]) {
            return std::make_unique<Error>("argument to len() cannot be null");
        }
        
        switch (args[0]->type()) {
            case STRING_OBJ: {
                String* str = dynamic_cast<String*>(args[0].get());
                if (str) {
                    return std::make_unique<Integer>(str->value.length());
                }
                break;
            }
            case ARRAY_OBJ: {
                Array* arr = dynamic_cast<Array*>(args[0].get());
                if (arr) {
                    return std::make_unique<Integer>(arr->elements.size());
                }
                break;
            }
            default:
                return std::make_unique<Error>("argument to len() not supported, got " + args[0]->inspect());
        }
        
        return std::make_unique<Error>("argument to len() not supported");
    });
    
    registerFunction("first", [](const std::vector<std::unique_ptr<Object>>& args) -> std::unique_ptr<Object> {
        if (args.empty()) {
            return std::make_unique<Error>("first() takes exactly one argument");
        }
        
        if (!args[0]) {
            return std::make_unique<Error>("argument to first() cannot be null");
        }
        
        if (args[0]->type() != ARRAY_OBJ) {
            return std::make_unique<Error>("argument to first() must be ARRAY, got " + args[0]->inspect());
        }
        
        Array* arr = dynamic_cast<Array*>(args[0].get());
        if (arr && !arr->elements.empty()) {
            // In a real implementation, we would need to copy the object
            return std::make_unique<Null>();
        }
        
        return std::make_unique<Null>();
    });
    
    registerFunction("rest", [](const std::vector<std::unique_ptr<Object>>& args) -> std::unique_ptr<Object> {
        if (args.empty()) {
            return std::make_unique<Error>("rest() takes exactly one argument");
        }
        
        if (!args[0]) {
            return std::make_unique<Error>("argument to rest() cannot be null");
        }
        
        if (args[0]->type() != ARRAY_OBJ) {
            return std::make_unique<Error>("argument to rest() must be ARRAY, got " + args[0]->inspect());
        }
        
        Array* arr = dynamic_cast<Array*>(args[0].get());
        if (arr) {
            auto result = std::make_unique<Array>();
            if (arr->elements.size() > 1) {
                // In a real implementation, we would copy the elements
                // For now, we just create an empty array
            }
            return std::move(result);
        }
        
        return std::make_unique<Error>("internal error in rest()");
    });
    
    registerFunction("push", [](const std::vector<std::unique_ptr<Object>>& args) -> std::unique_ptr<Object> {
        if (args.size() != 2) {
            return std::make_unique<Error>("push() takes exactly two arguments");
        }
        
        if (!args[0] || !args[1]) {
            return std::make_unique<Error>("arguments to push() cannot be null");
        }
        
        if (args[0]->type() != ARRAY_OBJ) {
            return std::make_unique<Error>("first argument to push() must be ARRAY, got " + args[0]->inspect());
        }
        
        Array* arr = dynamic_cast<Array*>(args[0].get());
        if (arr) {
            auto result = std::make_unique<Array>();
            // In a real implementation, we would copy the elements and add the new one
            // For now, we just create an empty array
            return std::move(result);
        }
        
        return std::make_unique<Error>("internal error in push()");
    });
}

void StandardLibrary::registerFunction(const std::string& name, 
                                     std::function<std::unique_ptr<Object>(const std::vector<std::unique_ptr<Object>>&)> func) {
    functions[name] = func;
}

std::unique_ptr<Object> StandardLibrary::callFunction(const std::string& name, 
                                                     const std::vector<std::unique_ptr<Object>>& args) {
    auto it = functions.find(name);
    if (it != functions.end()) {
        return it->second(args);
    }
    return std::make_unique<Error>("function not found: " + name);
}