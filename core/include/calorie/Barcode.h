// Barcode.h
#pragma once
#include <string>

enum class BarcodeKind {
    Linear1D,
    Matrix2D
};

enum class BarcodeFormat {
    EAN13,
    EAN8,
    UPC_A,
    UPC_E,
    QR_CODE,
    CODE_128,
    UNKNOWN
};

struct Barcode {
    BarcodeKind kind;
    BarcodeFormat format;
    std::string value;
};