#pragma once
#include <string>


constexpr auto PROMPT_START = "$ ";

using command_t = std::function<std::string(std::string)>;

const std::unordered_map<std::string, command_t> COMMANDS = {
  {"echo", execute_echo}, {"type", execute_type}
};


constexpr std::string execute_echo(std::string args){
    return args;
}

constexpr std::string execute_type(std::string args){
    if (COMMANDS.contains(args) | args=="exit") return args;
    return args + ": not found";
}
