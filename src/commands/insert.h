#ifndef INSERT_H
#define INSERT_H

#include "../command.h"
#include "../database.h"

void handleInsert(const Command& cmd, Database& db);

#endif