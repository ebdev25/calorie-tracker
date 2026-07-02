// BarcodeValidation.cpp
#include <calorie/BarcodeValidation.h>
#include <algorithm>
#include <cctype>

// helper digit check
static bool is_barcode_digits(std::string_view value) {
    return !value.empty() &&
        std::all_of(value.begin(), value.end(), [](char c) { // provide the func to run on each the barcode value via a lambda
            return std::isdigit(static_cast<unsigned char>(c)); // takes in each character in the specific string range, static cast to unsigned char
            // for safety since isdigit and other cctype functions don't work well with signed char where negative values can occur, avoids UB
        });
}

// precondition: value is entirely digits, in is_valid_barcode the AND fails before is_barcode_mod10 is called if is_barcode_digits returns false
// thus no isdigits check is needed to be made inside is_barcode_mod10, for this same reason, empty values also don't need to be checked for
// string_view used here to express non-ownership and read-only access
static bool is_barcode_mod10(std::string_view value) {
    if (value.size() < 2) return false; // assume for a valid value, at least 1 data digit and 1 checksum digit, thus anything smaller is invalid since
    // [data][check] model invalidated
    int sum = 0;
    bool multiply_by_3 = true;
    // protective cast to int since value.size() is unsigned size_t, guarantees no underflow if value.sie() == 1
    for (int i = static_cast<int>(value.size()) - 2; i >= 0; --i) { // start from rightmost non-check digit
        int digit = value[i] - '0';
        sum += multiply_by_3 ? digit * 3 : digit;
        multiply_by_3 = !multiply_by_3;
    }
    int check = value.back() - '0'; // checksum digit
    return (sum + check) % 10 == 0;
}

bool validate_checksum(BarcodeFormat format, std::string_view value) {
    switch (format) {
        case BarcodeFormat::EAN13:
        case BarcodeFormat::UPC_A:
        case BarcodeFormat::EAN8:
            return is_barcode_mod10(value);

        default:
            return true; // formats without checksums
    }
}

bool is_valid_barcode(const Barcode& barcode) {
    if (!is_barcode_digits(barcode.value))
        return false;

    switch (barcode.format) {
        case BarcodeFormat::EAN13:
            return barcode.value.length() == 13 &&
                   validate_checksum(barcode.format, barcode.value);

        case BarcodeFormat::UPC_A:
            return barcode.value.length() == 12 &&
                   validate_checksum(barcode.format, barcode.value);

        case BarcodeFormat::EAN8:
            return barcode.value.length() == 8 &&
                   validate_checksum(barcode.format, barcode.value);

        default:
            return !barcode.value.empty();
    }
}