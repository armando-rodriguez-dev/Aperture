#ifndef ADD_COMMAND_H
#define ADD_COMMAND_H

void runAddCommand(const int argc, const char *argv[]);

bool areFileArgumentsValid(const int argc, const char *argv[]);

bool addFilesToStaging(const int argc, const char *argv[]);

#endif