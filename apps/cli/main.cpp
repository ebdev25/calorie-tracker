#include "CameraV4L2.h"
#include <iostream>

int main() { 
    LinuxCamera camera;
    camera.open();
    auto img = camera.capture();
    if (!img) return 1;
    Image frame = *img;
    std::cout << "Dimensions: " << frame.width << " " << frame.height << std::endl;
    return 0;
}
