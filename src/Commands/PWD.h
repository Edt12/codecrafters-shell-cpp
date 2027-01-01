#pragma once
#include "BuiltIn.h"
#include "Command.h"


class PWD : public BuiltIn{

    public:
    PWD();
    
    virtual ~PWD();

   //Actual effect of the command  
    ECommandStatus execute() override;

    
};