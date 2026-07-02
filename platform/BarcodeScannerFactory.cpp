// BarcodeScannerFactory.cpp
#include "BarcodeScannerFactory.h"
#include <calorie/BarcodeScanner.h>

#ifdef __linux__
#include "linux/OpenCVBarcodeScanner.h"
#endif

std::unique_ptr<BarcodeScanner> create_barcode_scanner() {
    #ifdef __linux__
        return std::make_unique<OpenCVBarcodeScanner>(true); // debug mode currently hardcoded to true, make configurable later
    #else
        return nullptr;
    #endif
}