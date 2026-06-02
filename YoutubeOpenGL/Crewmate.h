#ifndef CREWMATE_H
#define CREWMATE_H

class Crewmate {

private:

    float pos_x;
    float pos_y;
    float pos_z;

    float rotation;

    void renderBlock(
        float width,
        float height,
        float depth
    );

public:

    Crewmate();

    void setPosition(
        float x,
        float y,
        float z
    );

    void setRotation(float angle);

    void draw();
};

#endif