// image.h
#pragma once
#include <vector>
#include <cstdint>
// have a pixel format with multiple formats
enum class PxFormat {
    Gray8, // grayscale, 1 byte, for barcode scanning
    RGB8, // rgb, 3 bytes, for regular camera view
};

struct Image {
    uint32_t width; // pixel width - use unsigned ints to avoid negative values for pixels
    uint32_t height; // pixel height
    PxFormat format; // either grayscale or rgb
    std::vector<uint8_t> pixels; // contiguous memory block representing bytes of pixels for each image
}; // each Image owns its memory thanks to the pixels vector