#include <iostream>
#include <format>
#include <string>
#include <filesystem>
#include <cstring>

#include "AddCommand.h"
#include "FsUtils.h"

namespace fs = std::filesystem;

void runAddCommand(const int &argumentsLength, char *commandLineArguments[]) {
    //Check argument length
    if (argumentsLength < 3) {
        std::cerr << "Nothing specified, nothing added.\n"
                     "hint: Maybe you wanted to say 'git add .'?";
        return;
    }

    //Check argument validity
    if (!areArgumentsValid(argumentsLength, commandLineArguments)) {
        std::string invalidArg = returnInvalidArgument(argumentsLength, commandLineArguments);
        std::cerr << std::format("fatal: pathspec '{}' did not match any file\n", invalidArg);
    }

    const fs::path projectDirectory = returnProjectRootFolderPath();
}

bool areArgumentsValid(const int &argumentsLength, char *commandLineArguments[]) {
    // "aperture add ."
    if (strcmp(commandLineArguments[2], ".") == 0) {
        std::cout << "You picked the dot" << std::endl;
        return true;
    }

    //Add depends on the current working directory
    const fs::path currentPath = fs::current_path();

    //Check whether each file is valid
    for (int i = 2; i < argumentsLength; i++) {
        if (!fs::exists(currentPath / fs::path(commandLineArguments[i])) ) {
            return false;
        }
    }

    return true;
}

std::string returnInvalidArgument(const int &argumentsLength, char *commandLineArguments[]) {
    const fs::path currentPath = fs::current_path();

    for (int i = 2; i < argumentsLength; i++) {
        if (!fs::exists(currentPath / fs::path(commandLineArguments[i])) ) {
            return commandLineArguments[i];
        }
    }

    throw std::logic_error("Unreachable: loop guaranteed to return a string");
}
