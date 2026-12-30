#ifndef FS_UTILS_H
#define FS_UTILS_H

#include <string>
#include <filesystem>

namespace fs = std::filesystem;

void createBinaryFile(const fs::path &targetFileDirectory, const std::string &binaryFileName);

/** Creates a compressed binary file of a file input
 * @param compressingTargetPath File which will be compressed
 * @param binaryFilePath existing file to write compressed binary to
 */
void compressFile(const fs::path &compressingTargetPath, const fs::path &binaryFilePath);

void decompressFile(const fs::path &targetFile, const std::string &fileHash);

#endif

