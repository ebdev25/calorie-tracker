#include <calorie/Camera.h>
#include <CameraFactory.h>
#include <memory>
#include <iostream>

int main() {
    //LinuxCamera camera; 
    std::unique_ptr<Camera> camera = create_camera(); // no camera->open() call in main because its auto opened by create_camera call
    // caller above owns its memory (allocated memory for camera) thanks to unique_ptr
    if (!camera) {
        std::cerr << "No camera available\n";
        return 1;
    }
    auto img = camera->capture();
    if (!img) {
        std::cerr << "Failed to capture image\n";
        return 1;
    }
    Image frame = *img;
    std::cout << "Dimensions: " << frame.width << " " << frame.height << std::endl;
    camera->close();
    return 0;
}
