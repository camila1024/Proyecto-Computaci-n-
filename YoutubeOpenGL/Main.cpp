    #define GLFW_INCLUDE_NONE

    #include <GLFW/glfw3.h>

    #ifdef _WIN32
    #include <windows.h>
    #endif

    #include <GL/gl.h>

    #include "SceneManager.h"

    int main() {

        if (!glfwInit())
            return -1;

        GLFWwindow* window =
            glfwCreateWindow(
                900,
                700,
                "Among Us Space Animation",
                NULL,
                NULL
            );

        if (!window) {

            glfwTerminate();

            return -1;
        }

        glfwMakeContextCurrent(window);

        SceneManager scene;

        scene.initialize(
            900,
            700
        );

        float previous_time =
            (float)glfwGetTime();

        while (
            !glfwWindowShouldClose(window)
            ) {

            float current_time =
                (float)glfwGetTime();

            float delta_time =
                current_time - previous_time;

            previous_time =
                current_time;

            scene.handleMouse(window);

            scene.handleKeyboard(window);

            scene.animate(delta_time);

            scene.render();

            glfwSwapBuffers(window);

            glfwPollEvents();
        }

        glfwTerminate();

        return 0;
    }

