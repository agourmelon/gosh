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

const std::string execute_echo(const std::string &args)
{
    return args;
}

const std::string execute_type(const std::string &args)
{
    if (COMMANDS.contains(args) || args == "exit")
        return args + " is a shell builtin";
    else
    {
        std::stringstream dirnames{PATH};
        std::string dirname;
        while (std::getline(dirnames, dirname, OS_PATHSEP))
        {
            const std::filesystem::path executable_path{dirname + "/" + args};
            if (
                std::filesystem::exists(executable_path) &&
                (std::filesystem::status(executable_path).permissions() & std::filesystem::perms::owner_exec) == std::filesystem::perms::owner_exec)
            {
                return args + " is " + executable_path.c_str();
            }
        }
        return args + ": not found";
    }
}
