#include "cd.h"

#include <filesystem>

#include "BuiltIn.h"
#include "hasArgs.h"
#include "Command.h"

cd::cd():BuiltIn("cd"),hasArgs(){
}

cd::~cd(){
    
}
ECommandStatus cd::execute(){
    std::filesystem::path path = this->args;
    if (std::filesystem::exists(path)) {
        std::filesystem::current_path(path);

    }else {
        std::cout << "cd: " << path << ": No such file or directory" << std::endl;
        printf("cd: %s: No such file or directory", path.string().c_str());
    }
    return ECommandStatus::STATUS_SUCCESS;
}

void cd::setArgs(std::string args){
    this->args = args;
}