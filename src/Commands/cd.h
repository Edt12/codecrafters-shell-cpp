#pragma once
#include "BuiltIn.h"
#include "Command.h"
#include "hasArgs.h"


class cd : public BuiltIn ,public hasArgs{

    public:
    cd();
    
    virtual ~cd();

   //Actual effect of the command  
    ECommandStatus execute() override;

    void setArgs(std::string args) override;
    
};