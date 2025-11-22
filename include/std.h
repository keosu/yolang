#ifndef STD_H
#define STD_H

#include "object.h"
#include <iostream>
#include <string>
#include <unordered_map>
#include <functional>
#include <vector>

class StandardLibrary {
private:
    std::unordered_map<std::string, 
                      std::function<std::unique_ptr<Object>(const std::vector<std::unique_ptr<Object>>&)> > functions;
    
public:
    StandardLibrary();
    void registerFunction(const std::string& name, 
                         std::function<std::unique_ptr<Object>(const std::vector<std::unique_ptr<Object>>&)> func);
    std::unique_ptr<Object> callFunction(const std::string& name, 
                                       const std::vector<std::unique_ptr<Object>>& args);
};

#endif // STD_H