#include "ViewerCamera.h"

ViewerCamera::ViewerCamera()
    : pos_x(0.0f),
    pos_y(-3.0f),
    pos_z(-25.0f),
    pitch(20.0f),
    yaw(0.0f) {
}

void ViewerCamera::rotate(
    float delta_x,
    float delta_y
) {

    yaw += delta_x;

    pitch += delta_y;

    if (pitch > 89.0f)
        pitch = 89.0f;

    if (pitch < -89.0f)
        pitch = -89.0f;
}

void ViewerCamera::zoomIn(float speed) {

    pos_z += speed;
}

void ViewerCamera::zoomOut(float speed) {

    pos_z -= speed;
}

float ViewerCamera::getX() const {

    return pos_x;
}

float ViewerCamera::getY() const {

    return pos_y;
}

float ViewerCamera::getZ() const {

    return pos_z;
}

float ViewerCamera::getPitch() const {

    return pitch;
}

float ViewerCamera::getYaw() const {

    return yaw;
}

