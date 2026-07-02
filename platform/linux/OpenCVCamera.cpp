// OpenCVCamera.cpp
// Open CV Cam Implementation
#include "OpenCVCamera.h"
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <cstring>
#include <cassert>

OpenCVCamera::OpenCVCamera()
    : cam(std::make_unique<cv::VideoCapture>()) {}

OpenCVCamera::~OpenCVCamera() {
    close();
}

void OpenCVCamera::open() {
    cam->open(0);
}

void OpenCVCamera::close() {
    if (!cam->isOpened()) return;
    cam->release();
}

// v1: grayscale only assumption
std::optional<Image> OpenCVCamera::capture() { // Need to convert from OpenCV's Mat -> Image
    if (!is_open()) return std::nullopt;
    Image frame;
    frame.format = PxFormat::Gray8;
    // don't know width and height just yet, need to ask OpenCV for a frame
    cv::Mat cvFrame; // create an open cv mat instance
    if (!cam->read(cvFrame)) {
        return std::nullopt;
    }  // call the read method on the VideoCapture instance cam to get a frame from the camera and store it into the cvFrame
    // at this point we have cvFrame with a filled buffer
    // we will need another frame to write the converted pixels into
    cv::Mat cvGray; // our grayscale frame
    // next we call a conversion function, using the original frame, the grayscale frame and the correct conversion encoding
    cv::cvtColor(cvFrame, cvGray, cv::COLOR_BGR2GRAY);
    assert(cvGray.type() == CV_8UC1); // stop execution if there's a type mismatch and we aren't in grayscale at this point
    // now we have cvGray, an open cv frame filled with the grayscale pixels, what is inside cvGray that we can extract and copy
    // into our Image frame defined at the start of this function? Need height and width and the pixels vector filled.
    frame.width = cvGray.cols;
    frame.height = cvGray.rows; // width and height filled thanks to the cv Mat having a cols and rows field
    frame.pixels.resize(frame.width * frame.height); // need to resize the pixels vector before copying over the per pixel data
    for (int y = 0; y < frame.height; ++y) { // loop starts at the top row of the image y = 0, covering rows 0, 1, 2, ..., frame.height - 1
        // essentially, one iteration per image row, each iteration of y moves to the next row down e.g. for image height = 4, rows indexed as y = 0 to y = 3
        const uint8_t* srcRow = cvGray.ptr<uint8_t>(y); // points to the start of the contiguous block that is the current y row
        uint8_t* dstRow = &frame.pixels[y * frame.width]; // points to the start of the contiguous block where current y row will go from the srcRow
        // the above points to the first byte of row y inside the destination pixel buffer
        // at y = 0, if the image width is 500, index 0-499 of the pixels vector is filled, then for y = 1, next row, index 500-1000 is filled and so on
        std::memcpy(dstRow, srcRow, frame.width); // the function call that actually does the filling
    }
    // now we have our Image frame fully filled and ready to return
    return frame;
}

bool OpenCVCamera::is_open() const {
    return cam->isOpened();
}