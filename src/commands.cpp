#include <string>
#include "commands.h"

constexpr std::string execute_echo(std::string args){
    return args;
}

constexpr std::string execute_type(std::string args){
    if (COMMANDS.contains(args) | args=="exit") return args;
    return args + ": not found";
}
