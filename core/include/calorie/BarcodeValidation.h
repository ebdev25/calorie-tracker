// BarcodeValidation.h
#pragma once
#include <string_view>
#include "Barcode.h"
// checksum functions and digit validation

// format-aware checksum validation
bool validate_checksum(BarcodeFormat format, std::string_view value);
// full structural validation (digits, length, checksum)
bool is_valid_barcode(const Barcode& barcode);