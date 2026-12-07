#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include "../command.h"
#include "../database.h"

void executeCommand(const Command& cmd, Database& db);

#endif