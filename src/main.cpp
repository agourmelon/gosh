#include "commands.h"
#include <array>
#include <iostream>
#include <string>

int main()
{
    while (true)
    {
        std::cout << std::unitbuf;
        std::cerr << std::unitbuf;

        std::cout << PROMPT_START;

        std::string prompt;
        std::getline(std::cin, prompt);
        const std::size_t first_word_end_pos = prompt.find_first_of(" ");
        const auto command_name = prompt.substr(0, first_word_end_pos);
        const auto args = prompt.substr(first_word_end_pos + 1);
        if (command_name == "exit")
            break;
        if (!COMMANDS.contains(command_name))
            printf("%s: command not found\n", command_name.c_str());
        else
        {
            const auto answer = COMMANDS.at(command_name)(args);
            printf("%s\n", answer.c_str());
        }
    }
}
