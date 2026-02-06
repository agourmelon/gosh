#include <iostream>
#include <string>

int main() {
  while (true) {
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    std::cout << "$ ";

    std::string command;
    std::getline(std::cin, command);
    printf("%s: command not found\n", command.c_str());
  }
}
