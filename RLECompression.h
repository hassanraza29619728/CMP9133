#ifndef RLE_COMPRESSION_H
#define RLE_COMPRESSION_H

#include "CompressionAlgorithm.h"

class RLECompression : public CompressionAlgorithm {
public:
    std::string compress(const std::string& data) override;
    std::string decompress(const std::string& data) override;
};

#endif
