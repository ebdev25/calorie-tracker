// OpenCVCamera.h
#pragma once
#include <calorie/Camera.h>
#include <calorie/Image.h>
#include <memory>
#include <optional>

namespace cv {
    class VideoCapture;
}

class OpenCVCamera : public Camera {
    public:
        OpenCVCamera();
        ~OpenCVCamera() override;
        void open() override;
        void close() override;
        std::optional<Image> capture() override;
        bool is_open() const override;
    private:
        std::unique_ptr<cv::VideoCapture> cam;
};