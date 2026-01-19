// CameraFactory.cpp
#include "CameraFactory.h"
#include <calorie/Camera.h>
#include "linux/OpenCVCamera.h"
#include <memory>

std::unique_ptr<Camera> create_camera() {
    auto cam = std::make_unique<OpenCVCamera>();
    cam->open();
    if (!cam->is_open()) {
        return nullptr;
    }
    return cam;
}