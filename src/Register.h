#pragma once
#include "Parser.h"
#include "Commands/echo.h"
#include "Commands/exitCommand.h"
#include "Commands/type.h"
//mechanism for adding new commands it these will just call
void registerCommands(Parser* parser);