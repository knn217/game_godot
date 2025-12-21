#pragma once
#include <cstdint>

enum CameraType : std::uint8_t {
    e_camera_perspective,
    e_camera_orthogonal,
    e_camera_frustum,
};
