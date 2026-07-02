// BarcodePipeline.h
#pragma once

#include <vector>
#include <optional>

#include <calorie/Barcode.h>
#include "BarcodeConfidenceFilter.h"

struct BarcodePipelineOptions {
    bool allow_ean8 = false;
};

class BarcodePipeline {
public:
    explicit BarcodePipeline(
        const BarcodeConfidenceFilter::Params& confidence_params,
        const BarcodePipelineOptions& options = {}
    );

    // process one frame of raw decoded barcodes
    // returns a stable + canonical barcode if one should be emitted
    std::optional<Barcode> process(const std::vector<Barcode>& raw);

    // reset entire pipeline state
    void reset();

private:
    BarcodeConfidenceFilter confidence_;
    BarcodePipelineOptions options_;
};