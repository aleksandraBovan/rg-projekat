// @formatter:off
#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
// @formatter:on

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cstdlib>
#include <cmath>

#include "Shader.h"
#include "stb_image.h"
#include "Texture2D.h"

void frame_buffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

int SCR_WIDTH = 800;
int SCR_HEIGHT = 600;

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "cetvrta-nedelja", NULL, NULL);
    if (!window)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, frame_buffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        glfwTerminate();
        return EXIT_FAILURE;
    }

    Shader shader("resources/shaders/vertexShader.vs",
                  "resources/shaders/fragmentShader.fs");

    Shader axisShader("resources/shaders/axisVertexSh.vs",
                      "resources/shaders/axisFragmentSh.fs");

    Shader projectionShader("resources/shaders/projectionVertexSh.vs",
                            "resources/shaders/projectionFragmentSh.fs");

    // RAVAN (pod, y = 0)
    float planeVertices[] = {
        -1.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 1.0f, 1.0f, 0.0f,
        1.0f, 0.0f, -1.0f, 1.0f, 1.0f,
        -1.0f, 0.0f, -1.0f, 0.0f, 1.0f
    };
    unsigned int planeIndices[] = {
        0, 1, 2,
        0, 2, 3
    };

    // RAVAN (zid, z = 0)
    float plane2Vertices[] = {
        -1.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        1.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        1.0f, -1.0f, 0.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, 0.0f, 0.0f, 1.0f
    };
    unsigned int plane2Indices[] = {
        0, 1, 2,
        0, 2, 3
    };


    // KVADRANT (jedinicni kvadrat, centar u (0,0))
    float vertices[] = {
        -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, // 0 levo dole
        0.5f, -0.5f, 0.0f, 1.0f, 0.0f, // 1 desno dole
        0.5f, 0.5f, 0.0f, 1.0f, 1.0f, // 2 desno gore
        -0.5f, 0.5f, 0.0f, 0.0f, 1.0f // 3 levo gore
    };
    unsigned int indices[] = {
        0, 1, 2,
        0, 2, 3
    };

    // OSE
    float axisVertices[] = {
        // X-osa
        -1.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 0.0f,
        // Y-osa
        0.0f, -1.0f, 0.0f,
        0.0f, 1.0f, 0.0f,
        // Z-osa
        0.0f, 0.0f, -1.0f,
        0.0f, 0.0f, 1.0f
    };

    // KOCKA
    float cubeVertices[] = {
        // Zadnja strana (Z = -0.5)
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
        0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
        // Prednja strana (Z = 0.5)
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 1.0f,
        // Leva strana (X = -0.5)
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
        -0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 1.0f,
        // Desna strana (X = 0.5)
        0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
        0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 1.0f,
        // Gornja strana (Y = 0.5)
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
        0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 0.0f,
        // Donja strana (Y = -0.5)
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 1.0f
    };

    unsigned int cubeIndices[] = {
        20, 21, 22, 22, 23, 20, // donja
        0, 1, 2, 2, 3, 0, // zadnja
        8, 9, 10, 10, 11, 8, // leva
        4, 5, 6, 6, 7, 4, // prednja
        12, 13, 14, 14, 15, 12, // desna
        16, 17, 18, 18, 19, 16 // gornja
    };

    // VAO / VBO / EBO

    // KVADRANT
    unsigned int VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // OSE
    unsigned int axisVAO, axisVBO;
    glGenVertexArrays(1, &axisVAO);
    glGenBuffers(1, &axisVBO);

    glBindVertexArray(axisVAO);
    glBindBuffer(GL_ARRAY_BUFFER, axisVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(axisVertices), axisVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    // POD
    unsigned int planeVAO, planeVBO, planeEBO;
    glGenVertexArrays(1, &planeVAO);
    glGenBuffers(1, &planeVBO);
    glGenBuffers(1, &planeEBO);

    glBindVertexArray(planeVAO);

    glBindBuffer(GL_ARRAY_BUFFER, planeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(planeVertices), planeVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, planeEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(planeIndices), planeIndices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    // ZID
    unsigned int plane2VAO, plane2VBO, plane2EBO;
    glGenVertexArrays(1, &plane2VAO);
    glGenBuffers(1, &plane2VBO);
    glGenBuffers(1, &plane2EBO);

    glBindVertexArray(plane2VAO);

    glBindBuffer(GL_ARRAY_BUFFER, plane2VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(plane2Vertices), plane2Vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, plane2EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(plane2Indices), plane2Indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);


    // KOCKA
    unsigned int cubeVAO, cubeVBO, cubeEBO;
    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &cubeVBO);
    glGenBuffers(1, &cubeEBO);

    glBindVertexArray(cubeVAO);

    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cubeIndices), cubeIndices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    Texture2D textures[7] = {
        Texture2D("resources/textures/wood.jpg", GL_LINEAR, GL_REPEAT),
        Texture2D("resources/textures/soil.jpg", GL_LINEAR, GL_REPEAT),
        Texture2D("resources/textures/metal.jpg", GL_LINEAR, GL_REPEAT),
        Texture2D("resources/textures/stone.jpg", GL_LINEAR, GL_REPEAT),
        Texture2D("resources/textures/floor.jpg", GL_LINEAR, GL_REPEAT),
        Texture2D("resources/textures/sky.jpg", GL_LINEAR, GL_REPEAT),
        Texture2D("resources/textures/wall.jpg", GL_LINEAR, GL_REPEAT)
    };

    shader.use();
    shader.setUniform1i("t0", 0);

    projectionShader.use();
    projectionShader.setUniform1i("t0", 0);

    axisShader.use();
    int colorLoc = glGetUniformLocation(axisShader.ID(), "axisColor");

    glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);

    glm::mat4 view = glm::lookAt(
        glm::vec3(1.5f, 1.5f, 3.0f), // pozicija oka (kamera)
        glm::vec3(0.0f, 0.3f, 0.0f), // tacka u koju gleda
        glm::vec3(0.0f, 1.0f, 0.0f) // "gore" vektor
    );

    glm::mat4 viewProjection = projection * view;

    glm::vec3 quadOffsets[4] = {
        glm::vec3(0.5f, 0.5f, 0.0f), // 1
        glm::vec3(-0.5f, 0.5f, 0.0f), // 2
        glm::vec3(-0.5f, -0.5f, 0.0f), // 3
        glm::vec3(0.5f, -0.5f, 0.0f) // 4
    };

    struct CubeInfo
    {
        glm::vec3 pos;
        float scale;
        int tex;
    };

    CubeInfo cubes[4] = {
        // na podu
        {glm::vec3(0.7f, 0.25f, 0.5f), 0.40f, 0},
        // ispod poda
        {glm::vec3(-0.9f, -0.5f, 1.0f), 0.40f, 1},
        // izmedju
        {glm::vec3(-0.9f, 0.0f, -0.5f), 0.70f, 2},
        // u vazduhu
        {glm::vec3(0.3f, 1.0f, 0.5f), 0.40f, 3}
    };
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        processInput(window);

        glClearColor(0.1137f, 0.2000f, 0.3294f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 identity = glm::mat4(1.0f);

        glDisable(GL_DEPTH_TEST);

        // kvadranti
        shader.use();
        glBindVertexArray(VAO);
        for (int i = 0; i < 4; i++)
        {
            textures[5].active(GL_TEXTURE0);
            glm::mat4 quadModel = glm::translate(glm::mat4(1.0f), quadOffsets[i]);
            shader.setMat4("model", quadModel);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)0);
        }
        glBindVertexArray(0);

        // ose
        axisShader.use();
        glBindVertexArray(axisVAO);
        glLineWidth(2.0f);
        axisShader.setMat4("model", identity);
        axisShader.setMat4("viewProjection", identity);

        glUniform3f(colorLoc, 1.0f, 0.0f, 0.0f);
        glDrawArrays(GL_LINES, 0, 2); // X

        glUniform3f(colorLoc, 0.0f, 1.0f, 0.0f);
        glDrawArrays(GL_LINES, 2, 2); // Y

        axisShader.setMat4("viewProjection", viewProjection);
        glUniform3f(colorLoc, 0.0f, 0.0f, 1.0f);
        glDrawArrays(GL_LINES, 4, 2); // Z

        glBindVertexArray(0);

        glEnable(GL_DEPTH_TEST);

        // pod
        projectionShader.use();
        projectionShader.setMat4("viewProjection", viewProjection);
        projectionShader.setMat4("model", identity);
        textures[4].active(GL_TEXTURE0);

        glBindVertexArray(planeVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)0);
        glBindVertexArray(0);

        // zid
        projectionShader.use();
        projectionShader.setMat4("viewProjection", viewProjection);

        glm::mat4 wallModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 1.0f, -1.0f));
        projectionShader.setMat4("model", wallModel);

        textures[6].active(GL_TEXTURE0);
        glBindVertexArray(plane2VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)0);
        glBindVertexArray(0);

        // kocke
        glBindVertexArray(cubeVAO);
        for (int i = 0; i < 4; i++)
        {
            textures[cubes[i].tex].active(GL_TEXTURE0);

            glm::mat4 m = glm::mat4(1.0f);
            m = glm::translate(m, cubes[i].pos);
            m = glm::scale(m, glm::vec3(cubes[i].scale));

            projectionShader.setMat4("model", m);
            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, (void*)0);
        }
        glBindVertexArray(0);
        glfwSwapBuffers(window);
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteVertexArrays(1, &axisVAO);
    glDeleteVertexArrays(1, &planeVAO);
    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteBuffers(1, &axisVBO);
    glDeleteBuffers(1, &planeVBO);
    glDeleteBuffers(1, &planeEBO);
    glDeleteBuffers(1, &cubeVBO);
    glDeleteBuffers(1, &cubeEBO);
    shader.deleteProgram();
    axisShader.deleteProgram();
    projectionShader.deleteProgram();
    glfwTerminate();
    return 0;
}

void frame_buffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, GL_TRUE);
    }
}
