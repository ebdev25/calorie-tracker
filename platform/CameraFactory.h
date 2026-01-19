// CameraFactory.h
#pragma once
#include <memory>

class Camera; // forward dec to avoid pulling in full def of abstract Camera interface

std::unique_ptr<Camera> create_camera(); // create and return default cam for current platform, caller owns returned cam
