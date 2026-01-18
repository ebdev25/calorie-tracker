// CameraV4L2.cpp
// linux stub implementation

#include "CameraV4L2.h"

void LinuxCamera::open() {
    if (!is_available()) return;
    isOpen = true;
}

void LinuxCamera::close() {
    if (!is_available()) return;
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
    if (!is_available()) return false;
    return isOpen;
}

bool LinuxCamera::is_available() const {
    return isAvailable;
}
