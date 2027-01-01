#ifndef INIT_COMMAND_H
#define INIT_COMMAND_H

#include <filesystem>


namespace fs = std::filesystem;

void runInitCommand(const int &argc);

bool doesApertureFolderExist();

bool doesFileExistInCurrentDirectory(const fs::path &currentPath, const fs::path &fileName);

bool doesFolderExistInCurrentDirectory(const fs::path &currentPath, const fs::path &folderName);

bool isCurrentApertureFolderValid(const fs::path &currentPath);

void createApertureDirectory(const fs::path &currentWorkingDirectory);

void reinitializeApertureDirectory(const fs::path &currentWorkingDirectory);

/**
    ├── COMMIT_EDITMSG       (file)
    ├── HEAD                 (file)
    ├── index                (binary file)
    ├── logs/
    │   └── HEAD             (text file)
    ├── objects/
        └── stores the compressed objects
    └── refs/
        └── heads/
            └── stores the hashes of the heads of each of the 
*/

#endif