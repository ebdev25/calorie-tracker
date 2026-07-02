// BarcodeScannerFactory.h
#pragma once
#include <memory>

// forward declaration only to avoid platform includes
class BarcodeScanner;

// create + return barcode scanner implementation for the selected platform
// returns nullptr if no scanner backend is available
std::unique_ptr<BarcodeScanner> create_barcode_scanner();
