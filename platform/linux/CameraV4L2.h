// CameraV4L2.h
// linux stub header
#pragma once
#include <calorie/Camera.h>
#include <calorie/Image.h>
#include <optional>

class LinuxCamera : public Camera {
    public:
        LinuxCamera() : isOpen(false), isAvailable(true) {} // constructor initializes member variables, doesn't declare them
        void open() override;
        void close() override;
        std::optional<Image> capture() override;
        bool is_open() const override;
        bool is_available() const override;
    private: // still need to be declared here
        bool isOpen;
        bool isAvailable;
};