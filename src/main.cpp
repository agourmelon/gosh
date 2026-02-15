#include "commands.h"
#include <array>
#include <iostream>
#include <string>
#include <ranges>
#include <sys/wait.h>
#include <unistd.h>

int main()
{
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    while (true)
    {

        std::cout << PROMPT_START;

        std::string prompt;
        std::getline(std::cin, prompt);
        const std::size_t first_word_end_pos = prompt.find_first_of(" ");
        const auto command_name = prompt.substr(0, first_word_end_pos);
        const auto args = prompt.substr(first_word_end_pos + 1);
        if (command_name == "exit")
            return 0;
        else if (BUILTINS.contains(command_name))
        {
            const auto answer = BUILTINS.at(command_name)(args);
            printf("%s\n", answer.c_str());
        }
        else if (auto executable{find_executable_in_paths(command_name)})
        {
            pid_t pid = fork();
            if (pid == 0)
            {
                std::vector<std::string> arg_list;
                std::string arg;
                std::istringstream args_stream(std::move(args));
                arg_list.emplace_back(command_name);
                while (args_stream >> arg)
                {
                    arg_list.emplace_back(arg);
                }
                auto args = arg_list |
                            std::views::transform([](auto &argument){ return argument.data(); }) |
                            std::ranges::to<std::vector<char*>>();
                args.push_back(nullptr);

                execvp(executable.value().c_str(), args.data());

                perror("execvp failed");
                exit(1);
            }
            else
            {
                int status;
                waitpid(pid, &status, 0);
            }
        }
        else
        {
            printf("%s: command not found\n", command_name.c_str());
        }
    }
}
