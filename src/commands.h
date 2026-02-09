#pragma once
#include <functional>
#include <map>
#include <string>

constexpr auto PROMPT_START = "$ ";

const std::string execute_echo(const std::string &args);
const std::string execute_type(const std::string &args);

using command_t = std::function<std::string(std::string)>;

const std::unordered_map<std::string, command_t> COMMANDS = {
    {"echo", execute_echo}, {"type", execute_type}};
