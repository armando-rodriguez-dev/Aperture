#include <iostream>
#include <string>
#include <array>
#include <filesystem>

#include "InitCommand.h"
#include "Crypto.h"
#include "FsUtils.h"

namespace fs = std::filesystem;

//Function Prototypes
static bool isValidCommand(const std::string &input, const std::array<std::string, 8> &command);
static fs::path returnProjectRootFolderPath();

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


int main(const int argc, char *argv[]) {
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
    }else if(command == "add") {
        std::cout << "Add selected, testing file compression currently" << std::endl;
    }

    return 0;
}

static bool isValidCommand(const std::string &input, const std::array<std::string, 8> &commands) {
    for(const std::string &command : commands) {
        if(input == command) {
            return true;
        }
    }

    return false;
}

// Searches the current directory and its parents for an Aperture project.
static fs::path returnProjectRootFolderPath() {
    fs::path currentPath = fs::current_path();
    const fs::path rootPath = currentPath.fs::path::root_path();

    while(!doesFolderExistInCurrentDirectory(currentPath, ".aperture")) {
        currentPath = currentPath.fs::path::parent_path();

        if(currentPath == rootPath) {
            return {};
        }
    }   

    return currentPath;
}