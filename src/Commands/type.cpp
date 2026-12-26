#include "type.h"
#include <unistd.h>
#include <filesystem>
#include <iostream>
#include "../utils.h"
type::type():BuiltIn("type"){
    
}
    
type::~type(){
    
}

//Actual effect of the command   
 ECommandStatus type::execute(){
     
    
     Parser parser(4);
     registerCommands(&parser);
     std::unique_ptr<Command> command = parser.Parse(this->args);
     if(command == nullptr){
         std::string filepath = getExecutable(this->args);
         if (!filepath.empty()) {
             if (access(filepath.c_str(),X_OK) == 0) {
                 std::cout << this->args << " is " << filepath << std::endl;

             }
         }else {
             std::cout<<this->args<<": not found" << "\n";
         }
     }else{
         command->getType();
     }
     
     return STATUS_SUCCESS;
 }

/**
 * Searches all path directorys for a specific file (command)
 * @param name name of file
 * @return file path of file
 */
std::string type::getExecutable(std::string name) {
    std::vector<std::string> parsedPaths = utils::parsePathVariable();
    for (const std::string& filePath : parsedPaths) {
        if (std::filesystem::exists(filePath)) {
            for (const auto& direntry : std::filesystem::directory_iterator(filePath)) {
                if (name == "my_exe") {
                    printf("filepath, %s", direntry.path().string().c_str());
                }
                if (std::filesystem::is_regular_file(direntry.path())) {
                    //std::cout << direntry.path().filename();
                    if (direntry.path().filename() == name) {
                        return direntry.path().string();
                    }
                }
            }
        }
    }
    return "";
}



void type::setArgs(std::string args){
    //gets rid of start of trailing spaces at the start of the string
    int startOfString = 0;
    for (char character: args) {
        if(character != ' '){
            break;
        }
        startOfString++;
    }
    this->args = args.substr(startOfString);
}

