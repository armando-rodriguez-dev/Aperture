#include "Crypto.h"

#include <botan/hash.h>
#include <botan/hex.h>
#include <filesystem>
#include <format>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

std::string hashFileSHA256(const std::filesystem::path &filePath) {
    std::ifstream targetFile(filePath, std::ios::binary);

    if (!targetFile.is_open()) {
        throw std::runtime_error(std::format("Failed to open file: {}", filePath.string()));
    }

    std::unique_ptr<Botan::HashFunction> hash1(Botan::HashFunction::create("SHA-256"));
    std::vector<uint8_t> buffer(65536);

    while(targetFile.good()) {
        targetFile.read(reinterpret_cast<char*>(buffer.data()), buffer.size());

        size_t readCount = targetFile.gcount();

        hash1->update(buffer.data(), readCount);
    }

    std::string returnHash = Botan::hex_encode(hash1->final());
    return returnHash;
}
