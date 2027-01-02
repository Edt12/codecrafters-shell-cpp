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
    //TODO args are being parsed with space in front which is then breaking this command?
    std::filesystem::path path = this->args;
    std::cout<<"cd:"<<path.string()<<std::endl;
    if (std::filesystem::exists(path)) {
        std::filesystem::current_path(path);

    }else {
        std::cout << "cd:" << path << ": No such file or directory" << std::endl;
    }
    return ECommandStatus::STATUS_SUCCESS;
}

void cd::setArgs(std::string args){
    this->args = args;
}