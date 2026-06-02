#include "SceneManager.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include <GL/gl.h>

#include <cmath>
#include <cstdlib>

namespace {

    double last_mouse_x = 450.0;
    double last_mouse_y = 350.0;

    bool first_mouse_click = true;

    constexpr float PI = 3.14159265f;

    constexpr float CURVE_SPEED = 0.18f;

    constexpr float CAMERA_SENSITIVITY = 0.12f;

    constexpr float CAMERA_ZOOM_SPEED = 0.08f;
}

SceneManager::SceneManager()
    : animation_progress(0.0f) {
}

// ==========================================
// OPENGL INITIALIZATION
// ==========================================

void SceneManager::initialize(
    int width,
    int height
) {

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    glEnable(GL_POINT_SMOOTH);

    glClearColor(
        0.0f,
        0.0f,
        0.03f,
        1.0f
    );

    float aspect_ratio =
        static_cast<float>(width)
        / static_cast<float>(height);

    const float near_plane = 1.0f;
    const float far_plane = 100.0f;
    const float field_of_view = 45.0f;

    float top =
        tan(field_of_view * PI / 360.0f)
        * near_plane;

    float right =
        top * aspect_ratio;

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    glFrustum(
        -right,
        right,
        -top,
        top,
        near_plane,
        far_plane
    );

    glMatrixMode(GL_MODELVIEW);
}

// ==========================================
// BEZIER EQUATION
// ==========================================

float SceneManager::bezierValue(
    float p0,
    float p1,
    float p2,
    float p3,
    float t
) {

    float inverse =
        1.0f - t;

    return
        inverse * inverse * inverse * p0 +
        3.0f * inverse * inverse * t * p1 +
        3.0f * inverse * t * t * p2 +
        t * t * t * p3;
}

// ==========================================
// ANIMATION
// ==========================================

void SceneManager::animate(float delta_time) {

    animation_progress +=
        delta_time * CURVE_SPEED;

    if (animation_progress >= 1.0f) {

        animation_progress = 0.0f;
    }

    float current_x =
        bezierValue(
            -15.0f,
            -12.0f,
            8.0f,
            14.0f,
            animation_progress
        );

    float current_z =
        bezierValue(
            -5.0f,
            15.0f,
            -15.0f,
            5.0f,
            animation_progress
        );

    crewmate.setPosition(
        current_x,
        0.0f,
        current_z
    );

    float future_t =
        animation_progress + 0.01f;

    if (future_t > 1.0f) {

        future_t = 1.0f;
    }

    float future_x =
        bezierValue(
            -15.0f,
            -12.0f,
            8.0f,
            14.0f,
            future_t
        );

    float future_z =
        bezierValue(
            -5.0f,
            15.0f,
            -15.0f,
            5.0f,
            future_t
        );

    float direction_x =
        future_x - current_x;

    float direction_z =
        future_z - current_z;

    float rotation_angle =
        atan2(direction_x, direction_z)
        * 180.0f
        / PI;

    crewmate.setRotation(rotation_angle);
}

// ==========================================
// MOUSE INPUT
// ==========================================

void SceneManager::handleMouse(GLFWwindow* window) {

    bool mouse_pressed =
        glfwGetMouseButton(
            window,
            GLFW_MOUSE_BUTTON_LEFT
        ) == GLFW_PRESS;

    if (!mouse_pressed) {

        first_mouse_click = true;

        return;
    }

    double current_mouse_x;
    double current_mouse_y;

    glfwGetCursorPos(
        window,
        &current_mouse_x,
        &current_mouse_y
    );

    if (first_mouse_click) {

        last_mouse_x = current_mouse_x;
        last_mouse_y = current_mouse_y;

        first_mouse_click = false;
    }

    float offset_x =
        static_cast<float>(
            current_mouse_x - last_mouse_x
            ) * CAMERA_SENSITIVITY;

    float offset_y =
        static_cast<float>(
            current_mouse_y - last_mouse_y
            ) * CAMERA_SENSITIVITY;

    viewer.rotate(
        offset_x,
        offset_y
    );

    last_mouse_x = current_mouse_x;
    last_mouse_y = current_mouse_y;
}

// ==========================================
// KEYBOARD INPUT
// ==========================================

void SceneManager::handleKeyboard(GLFWwindow* window) {

    if (
        glfwGetKey(window, GLFW_KEY_W)
        == GLFW_PRESS
        ) {

        viewer.zoomIn(
            CAMERA_ZOOM_SPEED
        );
    }

    if (
        glfwGetKey(window, GLFW_KEY_S)
        == GLFW_PRESS
        ) {

        viewer.zoomOut(
            CAMERA_ZOOM_SPEED
        );
    }
}

// ==========================================
// GALAXY BACKGROUND
// ==========================================

void SceneManager::renderGalaxyBackground() {

    float current_time =
        static_cast<float>(
            glfwGetTime()
            );

    // Small stars

    glPointSize(1.0f);

    glBegin(GL_POINTS);

    for (int i = 0; i < 400; i++) {

        srand(i + 100);

        float x =
            static_cast<float>(
                (rand() % 400) - 200
                );

        float y =
            static_cast<float>(
                (rand() % 400) - 200
                );

        float brightness =
            (rand() % 60) / 100.0f;

        glColor3f(
            brightness,
            brightness,
            brightness + 0.1f
        );

        glVertex3f(
            x,
            y,
            -90.0f
        );
    }

    glEnd();

    // Twinkling stars

    glPointSize(2.0f);

    glBegin(GL_POINTS);

    for (int i = 0; i < 80; i++) {

        srand(i + 500);

        float x =
            static_cast<float>(
                (rand() % 200) - 100
                );

        float y =
            static_cast<float>(
                (rand() % 200) - 100
                );

        float twinkle =
            (sin(current_time * 2.5f + i)
                * 0.4f)
            + 0.6f;

        glColor3f(
            twinkle,
            twinkle,
            twinkle
        );

        glVertex3f(
            x,
            y,
            -60.0f
        );
    }

    glEnd();

    // Nebula effect

    glPointSize(8.0f);

    glBegin(GL_POINTS);

    for (int i = 0; i < 100; i++) {

        srand(i + 999);

        float x =
            static_cast<float>(
                (rand() % 160) - 80
                );

        float y =
            static_cast<float>(
                (rand() % 160) - 80
                );

        if (i % 3 == 0) {

            glColor3f(
                0.2f,
                0.0f,
                0.4f
            );
        }
        else if (i % 3 == 1) {

            glColor3f(
                0.0f,
                0.1f,
                0.3f
            );
        }
        else {

            glColor3f(
                0.3f,
                0.0f,
                0.2f
            );
        }

        glVertex3f(
            x,
            y,
            -50.0f
        );
    }

    glEnd();
}

// ==========================================
// BEZIER CURVE DRAWING
// ==========================================

void SceneManager::renderBezierPath() {

    glColor3f(
        0.0f,
        1.0f,
        1.0f
    );

    glBegin(GL_LINE_STRIP);

    for (
        float t = 0.0f;
        t <= 1.0f;
        t += 0.01f
        ) {

        float x =
            bezierValue(
                -15.0f,
                -12.0f,
                8.0f,
                14.0f,
                t
            );

        float z =
            bezierValue(
                -5.0f,
                15.0f,
                -15.0f,
                5.0f,
                t
            );

        glVertex3f(
            x,
            0.0f,
            z
        );
    }

    glEnd();
}

// ==========================================
// MAIN RENDER
// ==========================================

void SceneManager::render() {

    glClear(
        GL_COLOR_BUFFER_BIT
        | GL_DEPTH_BUFFER_BIT
    );

    glLoadIdentity();

    glRotatef(
        viewer.getPitch(),
        1.0f,
        0.0f,
        0.0f
    );

    glRotatef(
        viewer.getYaw(),
        0.0f,
        1.0f,
        0.0f
    );

    glTranslatef(
        viewer.getX(),
        viewer.getY(),
        viewer.getZ()
    );

    renderGalaxyBackground();

    renderBezierPath();

    crewmate.draw();
}
