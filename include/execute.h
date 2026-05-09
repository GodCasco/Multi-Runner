#ifndef EXECUTE_H_
#define EXECUTE_H_

#include "structs.h"

void applyOpps(Command *command);
void execute(Command *command);
void executePipeline(Command *pipeline, int n);

#endif