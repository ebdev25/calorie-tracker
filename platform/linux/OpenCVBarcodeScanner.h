// OpenCVBarcodeScanner.h
#pragma once

#include <memory>
#include <calorie/BarcodeScanner.h>

/*Trying to keep the code PIMPL: Meaning the header only stores a pointer
to an INCOMPLETE and PRIVATE implementation type, the real implementation details are
handled in the .cpp, we also do not include open cv in this header file.*/
class OpenCVBarcodeScanner : public BarcodeScanner {
public:
    explicit OpenCVBarcodeScanner(bool debug = false); // debug here: constructor param (input value)
    ~OpenCVBarcodeScanner() override;

    std::vector<Barcode> scan(const Image& image) override;
    bool should_exit() const override;
private:
    bool _debug = false; // _debug here: member var (stored state: persists)
    bool exit_requested_ = false;
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
