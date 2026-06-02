#ifndef VIEWERCAMERA_H
#define VIEWERCAMERA_H

class ViewerCamera {

private:

    float pos_x;
    float pos_y;
    float pos_z;

    float pitch;
    float yaw;

public:

    ViewerCamera();

    void rotate(
        float delta_x,
        float delta_y
    );

    void zoomIn(float speed);

    void zoomOut(float speed);

    float getX() const;

    float getY() const;

    float getZ() const;

    float getPitch() const;

    float getYaw() const;
};

#endif

