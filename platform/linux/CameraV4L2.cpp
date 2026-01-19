// CameraV4L2.cpp
// linux stub implementation

#include "CameraV4L2.h"

void LinuxCamera::open() {
    isOpen = true;
}

void LinuxCamera::close() {
    isOpen = false;
}

std::optional<Image> LinuxCamera::capture() {
    if (!is_open()) return std::nullopt;
    Image frame;
    frame.format = PxFormat::Gray8;
    frame.width = 640;
    frame.height = 480;
    frame.pixels.resize(frame.width*frame.height);
    return frame;
}

bool LinuxCamera::is_open() const {
    return isOpen;
}
