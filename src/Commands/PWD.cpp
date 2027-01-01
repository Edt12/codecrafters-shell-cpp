#include "PWD.h"

#include <filesystem>

#include "BuiltIn.h"
#include "Command.h"

PWD::PWD():BuiltIn("PWD"){
}

PWD::~PWD(){
    
}
ECommandStatus PWD::execute(){
    std::cout << std::filesystem::current_path().string() << std::endl;
    return ECommandStatus::STATUS_SUCCESS;
}
 