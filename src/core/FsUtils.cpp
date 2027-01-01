#include <botan/compression.h>
#include <iostream>
#include <filesystem>
#include <format>
#include <fstream>
#include <string>
#include <fstream>

#include "FsUtils.h"
#include "InitCommand.h"

fs::path returnProjectRootFolderPath() {
    fs::path currentPath = fs::current_path();
    const fs::path rootPath = currentPath.fs::path::root_path();

    while(!doesFolderExistInCurrentDirectory(currentPath, ".aperture")) {
        currentPath = currentPath.fs::path::parent_path();

        //No aperture directory exists
        if(currentPath == rootPath) {
            throw std::runtime_error(
                "fatal: not an aperture repository (or any of the parent directories): .aperture"
            );
        }
    }
    return currentPath;
}

void createFile(const fs::path &targetDirectory, const std::string &fileName) {
    const fs::path newFilePath = targetDirectory / fs::path(fileName);
    std::ofstream createFile(newFilePath);
    createFile.close();
}


void compressFile(const fs::path &compressingTargetPath, const fs::path &binaryFilePath) {
    //Open the file in binary reading mode
    std::ifstream compressingFileTarget(compressingTargetPath,std::ios::binary | std::ios::in);
    //Open binary file to write compressed bytes to
    std::ofstream writeToBinaryFile;
    //create compression algorithm
    std::unique_ptr<Botan::Compression_Algorithm> zlibCompress(Botan::Compression_Algorithm::create("zlib"));
    //Buffer to store chunks of files being read
    Botan::secure_vector<uint8_t> buffer(65535);

    writeToBinaryFile.open(binaryFilePath, std::ios::binary | std::ios::out);

    //Initialize compression engine
    zlibCompress->start(9);

    if (!compressingFileTarget.is_open()) {
        throw std::runtime_error(std::format("Failed to open file: {}", compressingTargetPath.string()));
    }

    // While you can read bytes from the file
    while (compressingFileTarget.good()) {
        buffer.resize(65535);

        //Read from the file and into the buffer
        compressingFileTarget.read(reinterpret_cast<char *>(buffer.data()), buffer.size());

        //If buffer is not full
        if (compressingFileTarget.gcount() < 65535) {
            //Resize buffer to size of characters read
            buffer.resize(compressingFileTarget.gcount());

            //Compress remaining bytes and finish
            zlibCompress->finish(buffer);

            //Write compressed bytes to binary file
            writeToBinaryFile.write(reinterpret_cast<char *>(buffer.data()), buffer.size());
            break;
        }

        //Compress bytes in buffer
        zlibCompress->update(buffer);

        //Write compressed bytes to binary file
        writeToBinaryFile.write(reinterpret_cast<char *>(buffer.data()), buffer.size());
    }
}

void decompressFile(const fs::path &compressedTargetFile, const fs::path &decompressedOutputFile) {
    //Open the compressed file in binary reading mode
    std::ifstream compressedFile(compressedTargetFile,std::ios::binary | std::ios::in);

    //Open binary file to write decompressed bytes to
    std::ofstream outputFile;
    outputFile.open(decompressedOutputFile, std::ios::binary | std::ios::out);

    //create decompression algorithm
    std::unique_ptr<Botan::Decompression_Algorithm>zlibDecompress(Botan::Decompression_Algorithm::create("zlib"));

    //Buffer to store chunks of files being read
    Botan::secure_vector<uint8_t> buffer(65535);

    //Initialize decompression engine
    zlibDecompress->start();

    if (!compressedFile.is_open()) {
        throw std::runtime_error(std::format("Failed to open file: {}", compressedTargetFile.string()));
    }

    //While reading is valid
    while (compressedFile.good()) {
        buffer.resize(65535);

        //Read from file and into buffer
        compressedFile.read(reinterpret_cast<char *>(buffer.data()), buffer.size());

        //If buffer is not full
        if (compressedFile.gcount() < 65535) {
            //Resize buffer to size of characters read
            buffer.resize(compressedFile.gcount());

            //Decompress remaining bytes and finish
            zlibDecompress->finish(buffer);

            //Write decompressed bytes to binary file
            outputFile.write(reinterpret_cast<char *>(buffer.data()), buffer.size());
            break;
        }

        //Decompress bytes in buffer
        zlibDecompress->update(buffer);

        //Write decompressed bytes to output file
        outputFile.write(reinterpret_cast<char *>(buffer.data()), buffer.size());
    }
}
