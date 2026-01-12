#include "RLECompression.h"

std::string RLECompression::compress(const std::string& data) {
    std::string result;
    for (size_t i = 0; i < data.length(); i++) {
        int count = 1;
        while (i + 1 < data.length() && data[i] == data[i + 1]) {
            count++;
            i++;
        }
        result += data[i];
        result += std::to_string(count);
    }
    return result;
}

std::string RLECompression::decompress(const std::string& data) {
    std::string result;
    for (size_t i = 0; i < data.length(); i += 2) {
        char ch = data[i];
        int count = data[i + 1] - '0';
        result.append(count, ch);
    }
    return result;
}
