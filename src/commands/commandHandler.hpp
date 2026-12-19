#ifndef COMMAND_HANDLER_HPP
#define COMMAND_HANDLER_HPP

#include "../command.hpp"
#include "../database/database.hpp"

void executeCommand(const Command& cmd, Database& db);

#endif