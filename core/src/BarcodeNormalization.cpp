// BarcodeNormalization.cpp
#include <calorie/BarcodeNormalization.h>
#include <calorie/BarcodeValidation.h>
#include <optional>

std::optional<Barcode> normalize_barcode(const Barcode& barcode) {
    if (!is_valid_barcode(barcode))
        return std::nullopt;
    switch (barcode.format) {
        case BarcodeFormat::UPC_A: { // create new barcode and emit
            Barcode out;
            out.kind = BarcodeKind::Linear1D;
            out.format = BarcodeFormat::EAN13;
            out.value = "0" + barcode.value;
            return out;
        }
        case BarcodeFormat::EAN13: { // unchanged
            Barcode out = barcode;
            out.kind = BarcodeKind::Linear1D; // guarantee consistency with kind
            return out;
        }
        default: // QR and code 128 are discarded entirely due to being non food
            return std::nullopt;
    }
}