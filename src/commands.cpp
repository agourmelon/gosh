#include "commands.h"
#include <cstdlib>
#include <filesystem>
#include <ranges>
#include <string>
#include <vector>

#ifdef _WIN32
const char OS_PATHSEP(';');
#else
const char OS_PATHSEP(':');
#endif

std::string PATH = std::getenv("PATH");

std::optional<fs::path> find_executable_in_paths(const std::string &executable_name)
{
    std::stringstream dirnames{PATH};
    std::string dirname;
    while (std::getline(dirnames, dirname, OS_PATHSEP))
    {
        const fs::path executable_path{dirname + "/" + executable_name};
        if (
            fs::exists(executable_path) &&
            (fs::status(executable_path).permissions() & fs::perms::owner_exec) == fs::perms::owner_exec)
        {
            return executable_path;
        }
    }
    return std::nullopt;
}

const std::string execute_echo(const std::string &args)
{
    return args;
}

const std::string execute_type(const std::string &args)
{
    if (BUILTINS.contains(args) || args == "exit")
        return args + " is a shell builtin";
    if (auto executable_path{find_executable_in_paths(args)})
        return args + " is " + (*executable_path).c_str();
    return args + ": not found";
}

const std::string execute_pwd(const std::string &args)
{
    if (args!="") {
        return "pwd does not take any arguments, you passed the following args:" + args;
    }
    return fs::current_path();
}
