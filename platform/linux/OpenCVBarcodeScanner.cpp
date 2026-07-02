// OpenCVBarcodeScanner.cpp
#include "OpenCVBarcodeScanner.h"

#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/barcode.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>

struct OpenCVBarcodeScanner::Impl {
    cv::barcode::BarcodeDetector detector;
};

OpenCVBarcodeScanner::OpenCVBarcodeScanner(bool debug) : 
                    impl_(std::make_unique<Impl>()), _debug(debug) {}

OpenCVBarcodeScanner::~OpenCVBarcodeScanner() = default;

std::vector<Barcode> OpenCVBarcodeScanner::scan(const Image& image) {
    std::vector<Barcode> result;

    if (image.width == 0 || image.height == 0)
        return result;

    if (image.format != PxFormat::Gray8 || image.pixels.empty())
        return result;

    // wrap image buffer as cv::Mat which is zero-copy
    cv::Mat mat(
        static_cast<int>(image.height),
        static_cast<int>(image.width),
        CV_8UC1,
        const_cast<uint8_t*>(image.pixels.data())
    );

    // preprocessing
    cv::Mat equalized;
    cv::equalizeHist(mat, equalized);

    cv::Mat thresholded;
    cv::adaptiveThreshold(
        equalized,
        thresholded,
        255,
        cv::ADAPTIVE_THRESH_GAUSSIAN_C,
        cv::THRESH_BINARY,
        31,   // block size (odd)
        5     // constant subtracted
    );

    // barcode detection
    std::vector<std::string> decoded;
    std::vector<cv::barcode::BarcodeType> types;
    std::vector<cv::Point> points;

    auto try_decode = [&](const cv::Mat& img) -> bool {
        decoded.clear();
        types.clear();
        points.clear();
        return impl_->detector.detectAndDecode(img, decoded, types, points);
    };

    // try progressively stronger preprocessing
    bool ok =
        try_decode(mat) ||
        try_decode(equalized) ||
        try_decode(thresholded);

    // check if in debug mode and run debug mode processing
    if (_debug) {
        cv::Mat debugFrame;
        cv::cvtColor(mat, debugFrame, cv::COLOR_GRAY2BGR);
        if (points.size() >= 4) {
            for (size_t i = 0; i + 3 < points.size(); i += 4) {
                for (int j = 0; j < 4; ++j) {
                    cv::line(debugFrame, points[i+j], points[i + (j + 1) % 4],
                        cv::Scalar(0, 255, 0), 2);
                }
            }
        }
        for (const auto& text : decoded) {
            if (!text.empty()) {
                std::cout << "Decoded: " << text << "\n";
            }
        }
        cv::imshow("Barcode debug", debugFrame);
        int key = cv::waitKey(1);
        if (key == 27) { // esc exit
            exit_requested_ = true;
        }
    }

    if (!ok)
        return result;

    // map to core barcode obj
    for (const auto& text : decoded) {
        if (text.empty())
            continue;

        Barcode b;
        b.kind   = BarcodeKind::Linear1D;
        b.format = BarcodeFormat::UNKNOWN; // resolved later by core
        b.value  = text;

        result.push_back(std::move(b));
    }

    return result;
}

bool OpenCVBarcodeScanner::should_exit() const {
    return exit_requested_;
}