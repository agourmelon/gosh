#pragma once
#include <filesystem>
#include <functional>
#include <map>
#include <optional>
#include <string>

namespace fs = std::filesystem;

constexpr auto PROMPT_START = "$ ";

const std::string execute_echo(const std::string &args);
const std::string execute_type(const std::string &args);
const std::string execute_pwd(const std::string &args);

using command_t = std::function<std::string(std::string)>;

const std::unordered_map<std::string, command_t> BUILTINS = {
    {"echo", execute_echo}, {"type", execute_type}, {"pwd", execute_pwd}};

std::optional<fs::path> find_executable_in_paths(const std::string &executable_name);
