#ifndef COMPRESSION_ALGORITHM_H
#define COMPRESSION_ALGORITHM_H

#include <string>

class CompressionAlgorithm {
public:
    virtual ~CompressionAlgorithm() {}
    virtual std::string compress(const std::string& data) = 0;
    virtual std::string decompress(const std::string& data) = 0;
};

#endif
