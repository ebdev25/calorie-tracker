// BarcodeScanner.h
#pragma once
#include <vector>
#include "Barcode.h"
#include <calorie/Image.h>
// stateless, no platform types
class BarcodeScanner {
public:
    virtual ~BarcodeScanner() = default;
    virtual std::vector<Barcode> scan(const Image& image) = 0;
    virtual bool should_exit() const { return false; } // esc exit - lifecycle hook
};