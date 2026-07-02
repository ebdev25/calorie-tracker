// main.cpp
#include <calorie/Camera.h>
#include <CameraFactory.h>
#include <BarcodeScannerFactory.h>

#include <calorie/BarcodeScanner.h>
#include <common/BarcodePipeline.h>

#include <memory>
#include <iostream>
/*
int main() {
    // camera
    std::unique_ptr<Camera> camera = create_camera(); // no camera->open() call in main because its auto opened by create_camera call
    if (!camera) { // caller above owns its memory (allocated memory for camera) thanks to unique_ptr
        std::cerr << "No camera available\n";
        return 1;
    }

    auto img = camera->capture();
    if (!img) {
        std::cerr << "Failed to capture image\n";
        return 1;
    }

    Image frame = *img;

    // barcode scanner
    auto scanner = create_barcode_scanner();
    if (scanner) {
        auto barcodes = scanner->scan(frame); // scanner produces raw data

        for (const auto& b : barcodes) {
            if (!is_valid_barcode(b)) // core enforces invariants
                continue;

            auto norm = normalize_barcode(b); // canonicalization by normalizing
            if (!norm)
                continue;

            std::cout << "Barcode: " << norm->value << "\n";
        }
    } else {
        std::cerr << "No barcode scanner available\n";
    }

    std::cout << "Dimensions: " << frame.width << " " << frame.height << std::endl;

    camera->close();
    return 0;
}
*/

// live feed version of main
int main() {
    std::unique_ptr<Camera> camera = create_camera(); // cam
    if (!camera) {
        std::cerr << "No camera available\n";
        return 1;
    }
    auto scanner = create_barcode_scanner(); // bcode scanner
    if (!scanner) {
        std::cerr << "No barcode scanner available\n";
        return 1;
    }
    BarcodeConfidenceFilter::Params params;
    BarcodePipeline pipeline(params);
    // main loop
    while (camera->is_open()) {
        auto img = camera->capture();
        if (!img)
            continue;

        const Image& frame = *img;

        // decode raw barcodes
        auto raw = scanner->scan(frame);
        if (!raw.empty()) std::cout << "Raw count: " << raw.size() << "\n";

        // process through pipeline
        auto emitted = pipeline.process(raw);

        // print if stable
        if (emitted) {
            std::cout << "Barcode: "
                    << emitted->value
                    << std::endl;
        }

        if (scanner->should_exit())
            break;
    }
    return 0;
}