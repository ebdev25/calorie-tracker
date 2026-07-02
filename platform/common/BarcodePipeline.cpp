// BarcodePipeline.cpp
#include "BarcodePipeline.h"

#include <iostream>
#include <calorie/BarcodeValidation.h>
#include <calorie/BarcodeNormalization.h>

static BarcodeFormat infer_format_from_value(std::string_view value) {
    if (value.size() == 13) return BarcodeFormat::EAN13;
    if (value.size() == 12) return BarcodeFormat::UPC_A;
    if (options_.allow_ean8 && value.size() == 8) return BarcodeFormat::EAN8;
    return BarcodeFormat::UNKNOWN;
}

BarcodePipeline::BarcodePipeline(
    const BarcodeConfidenceFilter::Params& confidence_params,
    const BarcodePipelineOptions& options
)
    : confidence_(confidence_params),
    options_(options)
{}

std::optional<Barcode>
BarcodePipeline::process(const std::vector<Barcode>& raw)
{
    std::vector<Barcode> cleaned;

    // validate + normalize
    for (const auto& raw_barcode : raw) {
        Barcode b = raw_barcode;
        if (b.format == BarcodeFormat::UNKNOWN) {
            b.format = infer_format_from_value(b.value);
        }

        bool valid = is_valid_barcode(b);
        
        std::cout
            << "[PIPELINE] "
            << b.value
            << " format=" << static_cast<int>(b.format)
            << " valid=" << std::boolalpha << valid
            << '\n';

        if (!valid)
            continue;

        auto norm = normalize_barcode(b);
        if (!norm)
            continue;

        cleaned.push_back(*norm);
    }

    // feed into confidence filter
    confidence_.push_frame(cleaned);

    // ask if something stable should be emitted
    return confidence_.poll_emit();
}

void BarcodePipeline::reset()
{
    confidence_.reset();
}