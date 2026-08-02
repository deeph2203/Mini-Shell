#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "helpers.h"

void executeCommand(vector<string> args, bool background, string infile, string outfile, bool append);
void executePipeline(vector<vector<string>> commands);

#endif