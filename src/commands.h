#pragma once
#include <string>
#include <map>
#include <functional>

constexpr auto PROMPT_START = "$ ";

constexpr std::string execute_echo(std::string args);
constexpr std::string execute_type(std::string args);

using command_t = std::function<std::string(std::string)>;

const std::unordered_map<std::string, command_t> COMMANDS = {
  {"echo", execute_echo}, {"type", execute_type}
};

