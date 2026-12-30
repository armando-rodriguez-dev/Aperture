#ifndef CRYPTO_H
#define CRYPTO_H

#include <string>
#include <filesystem>

/** Get a file's SHA-256 with its path
 * @param filePath Path for file to hash
 * @return SHA-256 of file as a string
 */
std::string hashFileSHA256(const std::filesystem::path &filePath);

#endif
