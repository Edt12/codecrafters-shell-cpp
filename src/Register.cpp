#include "Register.h"

#include "Commands/cd.h"
#include "Commands/PWD.h"
//mechanism for adding new commands it these will just call
void registerCommands(Parser* parser){
    parser->RegisterCommand("echo", &instanciateCommand<echo>);
    parser->RegisterCommand("exit", &instanciateCommand<exitCommand>);
    parser->RegisterCommand("type", &instanciateCommand<type>);
    parser->RegisterCommand("pwd", &instanciateCommand<PWD>);
    parser->RegisterCommand("cd", &instanciateCommand<cd>);
}