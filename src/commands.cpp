#include <string>
#include "commands.h"

const std::string execute_echo(const std::string& args){
    return args;
}

const std::string execute_type(const std::string& args){
    if (COMMANDS.contains(args) | args=="exit")
        return args + " is a shell builtin";
    return args + ": not found";
}
