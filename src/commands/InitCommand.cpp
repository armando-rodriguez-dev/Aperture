#include <filesystem>
#include <fstream>
#include <iostream>

#include "InitCommand.h"

namespace fs = std::filesystem;

void runInitCommand(const int &argc) {
    if(argc > 2) {
        std::cerr << "usage: aperture init \n";
        return;
    }

    const fs::path currentPath = fs::current_path();

    //check whether there exists a ".aperture" folder, if none exist create a new one
    if(!doesApertureFolderExist()) {
        createApertureDirectory(currentPath);
        std::cout << "Initialized empty Aperture repository in " << currentPath << "\n";
        return;
    }

    //Check whether existing .aperture folder is valid, if not then reinitialize .aperture
    if(!isCurrentApertureFolderValid(currentPath)) {
        reinitializeApertureDirectory(currentPath);
        std::cout << "Reinitialized existing Aperture repository in " << currentPath << "\n";
    }
}

bool doesFileExistInCurrentDirectory(const fs::path &currentPath, const fs::path &fileName) {
    const fs::path targetPath = currentPath / fileName;
        
    return fs::exists(targetPath);
}

bool doesFolderExistInCurrentDirectory(const fs::path &currentPath, const fs::path &folderName) {
    const fs::path targetPath = currentPath / folderName;

    return fs::is_directory(targetPath);
}

bool doesApertureFolderExist() {
    const fs::path currentWorkingDirectory = fs::current_path();

    return doesFolderExistInCurrentDirectory(currentWorkingDirectory, ".aperture");
}

bool isCurrentApertureFolderValid(const fs::path &currentPath) {
    const bool missingRequiredRootFiles =
        !doesFileExistInCurrentDirectory(currentPath, "COMMIT_EDITMSG") ||
        !doesFileExistInCurrentDirectory(currentPath, "HEAD") ||
        !doesFileExistInCurrentDirectory(currentPath, "index");

    if (missingRequiredRootFiles) {
        return false;
    }

    const bool missingRequiredRootFolders =
        !doesFolderExistInCurrentDirectory(currentPath, "logs") ||
        !doesFolderExistInCurrentDirectory(currentPath, "objects") ||
        !doesFolderExistInCurrentDirectory(currentPath, "refs");

    if (missingRequiredRootFolders) {
        return false;
    }

    // Check for required subfolders and files in folders
    const fs::path refsFolderPath = currentPath / fs::path("refs");
    const fs::path logsFolderPath = currentPath / fs::path("logs");

    const bool missingHeadsSubfolder =
        !doesFolderExistInCurrentDirectory(refsFolderPath, "heads");

    const bool missingHEADFile =
        !doesFileExistInCurrentDirectory(refsFolderPath, "HEAD");

    if (missingHEADFile || missingHeadsSubfolder) {
        return false;
    }

    return true;
}

void createApertureDirectory(const fs::path &currentWorkingDirectory) {
    fs::path apertureRoot = currentWorkingDirectory / ".aperture";     //folder

    fs::path headFileInApertureRoot = apertureRoot / "HEAD";           //file
    fs::path indexFile = apertureRoot / "index";                       //file

    fs::path logsFolder = apertureRoot / "logs";                       //folder
    fs::path headFileInLogsFolder = logsFolder / "HEAD";               //file

    fs::path objectsFolder = apertureRoot / "objects";                 //folder
    fs::path refsFolder = apertureRoot / "refs";                       //folder
    fs::path headsFolderInRefs = refsFolder / "heads";                 //folder

    fs::create_directory(apertureRoot);
    fs::create_directory(logsFolder);
    fs::create_directory(objectsFolder);
    fs::create_directory(refsFolder);
    fs::create_directory(headsFolderInRefs);

    std::ofstream Head_File(headFileInApertureRoot);
    std::ofstream Index_File(indexFile);
    std::ofstream Head_File_In_Log(headFileInLogsFolder);

    Head_File.close();
    Index_File.close();
    Head_File_In_Log.close();
}

void reinitializeApertureDirectory(const fs::path &currentWorkingDirectory) {
    //check the folders and files and create whichever ones ar missing.
    fs::path apertureRoot = currentWorkingDirectory / ".aperture";     //folder

    fs::path headFileInApertureRoot = apertureRoot / "HEAD";           //file
    fs::path indexFile = apertureRoot / "index";                       //file

    fs::path logsFolder = apertureRoot / "logs";                       //folder
    fs::path headFileInLogsFolder = logsFolder / "HEAD";               //file

    fs::path objectsFolder = apertureRoot / "objects";                 //folder
    fs::path refsFolder = apertureRoot / "refs";                       //folder
    fs::path headsFolderInRefs = refsFolder / "heads";                 //folder

    //do folders exist
    if(!doesFolderExistInCurrentDirectory(apertureRoot, "logs")) {
        fs::create_directory(logsFolder);
    }

    if(!doesFolderExistInCurrentDirectory(apertureRoot, "objects")) {
        fs::create_directory(objectsFolder);
    }

    if(!doesFolderExistInCurrentDirectory(apertureRoot, "refs")) {
        fs::create_directory(refsFolder);
    }

    if(!doesFolderExistInCurrentDirectory(refsFolder, "heads")) {
        fs::create_directory(headsFolderInRefs);
    }

    //do files exist
    if(!doesFileExistInCurrentDirectory(apertureRoot, "HEAD")) {
        std::ofstream{headFileInApertureRoot};
    }

    if(!doesFileExistInCurrentDirectory(apertureRoot, "index")) {
        std::ofstream{indexFile};
    }

    if(!doesFileExistInCurrentDirectory(logsFolder, "HEAD")) {
        std::ofstream{headFileInLogsFolder};
    }
}