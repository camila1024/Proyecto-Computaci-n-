#ifndef SCENEMANAGER_H
#define SCENEMANAGER_H

#include "ViewerCamera.h"
#include "Crewmate.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

class SceneManager {

private:

    ViewerCamera viewer;

    Crewmate crewmate;

    float animation_progress;

    float bezierValue(
        float p0,
        float p1,
        float p2,
        float p3,
        float t
    );

    void renderBezierPath();

    void renderGalaxyBackground();

public:

    SceneManager();

    void initialize(
        int width,
        int height
    );

    void animate(float delta_time);

    void render();

    void handleMouse(GLFWwindow* window);

    void handleKeyboard(GLFWwindow* window);
};

#endif

