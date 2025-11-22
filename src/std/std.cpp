#include "std.h"
#include <iostream>

StandardLibrary::StandardLibrary() {
    // Register built-in functions
    registerFunction("print", [](const std::vector<std::unique_ptr<Object>>& args) {
        for (size_t i = 0; i < args.size(); ++i) {
            if (i > 0) std::cout << " ";
            if (args[i]) {
                std::cout << args[i]->inspect();
            }
        }
        std::cout << std::endl;
        return std::make_unique<Null>();
    });
    
    registerFunction("input", [](const std::vector<std::unique_ptr<Object>>& args) {
        std::string line;
        std::getline(std::cin, line);
        return std::make_unique<String>(line);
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