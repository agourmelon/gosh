#include <iostream>
#include <string>

int main() {
  while (true) {
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    std::cout << "$ ";

    std::string command;
    std::getline(std::cin, command);
    if (command == "exit") break;
    if (command.starts_with("echo")) {
      auto istream = command.substr(5);
      printf("%s\n", istream.c_str());
    }
    else printf("%s: command not found\n", command.c_str());
  }
}
