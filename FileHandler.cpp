#include "FileHandler.h"
#include <fstream>

std::string FileHandler::readFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
}

void FileHandler::writeFile(const std::string& path, const std::string& data) {
    std::ofstream file(path, std::ios::binary);
    file << data;
}
