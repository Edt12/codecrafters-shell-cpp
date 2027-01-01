#include <assert.h>
#include <complex>

#include "Commands/Command.h"
#include "Parser.h"
#include "Register.h"
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <unistd.h>
#include <vector>
#include "utils.h"
#include <sys/wait.h> // for wait()



static std::vector<std::string> parseExternalCommand(std::string input) {
    std::vector<std::string> commandsWithArgs = std::vector<std::string>();

    int j = 0;
    for (int i = 0; i <= input.length(); i++) {
        if (input[i] == ' ' || i == input.length()) {
            commandsWithArgs.push_back(input.substr(j,i - j));
            j = i + 1;
        }
    }
    return std::move(commandsWithArgs);
}
/**
 * Checks to see if command is an external command, if it is executes it and passes args
 */
static std::string findExternalCommand(const std::string &name) {

    std::vector<std::string> parsedPaths = utils::parsePathVariable();
    for (const std::string& filePath : parsedPaths) {
        if (std::filesystem::exists(filePath)) {
            for (const auto& direntry : std::filesystem::directory_iterator(filePath)) {
                if (std::filesystem::is_regular_file(direntry.path())) {
                    //std::cout << direntry.path().filename();
                    if (direntry.path().filename() == name) {
                        if (access(direntry.path().c_str(),X_OK) == 0) {
                            return direntry.path().string();

                        }
                    }
                }
            }
        }
    }
    return "";


}

static bool executeExternalCommand(std::string input) {
    std::vector<std::string> commandsWithArgs = parseExternalCommand(input);
    std::string commandPath = "";
    if (!commandsWithArgs.empty()) {
        commandPath = findExternalCommand(commandsWithArgs.front());

    }else {
        std::cout << input << ": not found" << "\n";
        return false;
    }
    std::vector<char*> charCommands = std::vector<char*>();
    for (auto& args : commandsWithArgs ) {
        charCommands.push_back(args.data());
    }
    charCommands.push_back(nullptr);
    pid_t pid = fork();

    if (pid == 0) {
        if (execv(commandPath.c_str(),charCommands.data()) == -1) {
            std::cout << input << ": command not found" << "\n";
            //127 status code for command not found
            _exit(127);
        }
    }else if (pid == -1){
        std::cout << "Failed to create process"<< std::endl;
        return false;
    }else {
        int status;
        waitpid(pid, &status, 0);
    }

    return true;


}


int main(int argc, char **argv) {
    
    std::unique_ptr<Parser> parser = std::make_unique<Parser>(4);
    registerCommands(parser.get());
    //std::cout << getenv("PATH") << "\n \n";

    //std::vector<std::string> parsedPaths = utils::parsePathVariable();
    //for (std::string filePaths : parsedPaths) {
      //  std::cout << filePaths << "\n";
    //}
    while (true) {

        std::string input = "";

        std::cout << "$ ";
        std::cout << std::unitbuf;
        std::cerr << std::unitbuf;
        std::getline(std::cin, input);

        if (input == "exit") {
            std::cout << "exit triggered" << std::endl;
            break;
        }else {
            std::unique_ptr<Command> command = parser->Parse(input);
            // Case where no command is found by the parser
            if (command == nullptr) {
                executeExternalCommand(input);
                std::cout << std::unitbuf;
                std::cerr << std::unitbuf;

            } else {
                ECommandStatus status = command->execute();
                std::cout << std::unitbuf;
                std::cerr << std::unitbuf;
                if (status == STATUS_EXIT) {
                    break;
                }
            }
        }


    }
  return 0;
}


