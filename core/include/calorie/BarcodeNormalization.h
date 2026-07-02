// BarcodeNormalization.h
#pragma once
#include <optional>
#include "Barcode.h"

// normalize structurally sound barcode after validation into format
std::optional<Barcode> normalize_barcode(const Barcode& barcode);