#include <iostream>
#include <string>
#include <array>
#include <filesystem>

#include "InitCommand.h"
#include "AddCommand.h"
#include "FsUtils.h"

namespace fs = std::filesystem;

//Function Prototypes
static bool isValidCommand(const std::string &input, const std::array<std::string, 8> &command);

const std::array<std::string, 8> COMMANDS = {
    "init",
    "status",
    "add",
    "commit",
    "log",
    "diff",
    "restore",
    "help"
};


int main(const int argc, char **argv) {
    //Not Enough Arguments
    if(argc <= 1) {
        std::cerr
            << "error: no commands provided\n"
            << "Usage: aperture <command> [arguments]\n"
            << "Run 'aperture help' for more information\n";
        return 1;
    }

    const std::string command = argv[1];

    //Invalid Command
    if(!isValidCommand(command, COMMANDS)) {
        std::cerr
            << "error: '"
            << argv[1]
            << "' is not a valid aperture command\n"
            << "Run 'aperture help' to see available commands\n";

        return 1;
    }

    //Init and Help do not required .aperture to exist
    if(command == "init") {
        if(argc > 2) {
            std::cerr << "usage: aperture init \n";
            return 1;
        }

        const fs::path currentPath = fs::current_path();

        //check whether there exists a ".aperture" folder, if none exist create a new one
        if(!doesApertureFolderExist()) {
            createApertureDirectory(currentPath);
            std::cout << "Initialized empty Aperture repository in " << currentPath << "\n";
            return 0;
        }

        //check whether the folder is valid, if not valid then reinitialize the folder
        if(!isCurrentApertureFolderValid(currentPath)) {
            reinitializeApertureDirectory(currentPath);
        }

        std::cout << "Reinitialized existing Aperture repository in " << currentPath << "\n";
        return 0;
    }

    //All commands which require .aperture
    try {
        fs::path rootFolder = returnProjectRootFolderPath();

        if(command == "add") {
            runAddCommand(argc, argv);
        }

        return 0;
    }catch (const std::runtime_error &e) {
        std::cerr << e.what() << "\n";
        return 128;
    }
}

static bool isValidCommand(const std::string &input, const std::array<std::string, 8> &commands) {
    for(const std::string &command : commands) {
        if(input == command) {
            return true;
        }
    }
    return false;
}