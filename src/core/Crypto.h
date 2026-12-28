#ifndef CRYPTO_H
#define CRYPTO_H

#include <string>
#include <filesystem>

std::string hashFileSHA256(const std::filesystem::path &filePath);

#endif
