#ifndef SELECT_H
#define SELECT_H

#include "../command.h"
#include "../database.h"

void handleSelect(const Command& cmd, Database& db);

#endif