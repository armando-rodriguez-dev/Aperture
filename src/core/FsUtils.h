#ifndef FS_UTILS_H
#define FS_UTILS_H

#include <string>
#include <fstream>
#include <filesystem>

namespace fs = std::filesystem;

/** Find the root folder with .aperture
 * @return path of project root folder
 */
fs::path returnProjectRootFolderPath();

/** Create an empty file
 * @param targetDirectory Directory of where to create binary file
 * @param fileName Name of file being created
 */
void createFile(const fs::path &targetDirectory, const std::string &fileName);

/** Creates a compressed binary file
 * @param compressingTargetPath File which will be compressed
 * @param binaryFilePath existing file to write compressed binary to
 */
void compressFile(const fs::path &compressingTargetPath, const fs::path &binaryFilePath);

/** Decompresses a compressed binary file
 * @param targetFile File being decompressed
 * @param decompressedOutputFile Output of decompressed binary
 */
void decompressFile(const fs::path &targetFile, const fs::path &decompressedOutputFile);

#endif

