#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <algorithm>
#include "../Header/Util.h"
#include <iostream>
#include <vector>
#define _CRT_SECURE_NO_WARNINGS
#include <cmath>
#include "../Header/stb_easy_font.h"

using namespace std;

float offsetX = 0.5f;
float offsetY = 0.5f;
float zoom = 0.1f;

unsigned mapTex;
unsigned pinTex;

unsigned textShader;
unsigned textVAO, textVBO;

GLFWcursor* cursor;
bool isWalkingMode = true;


struct Point {
    float x, y;
};

vector<Point> measurePoints;
float totalDistance = 0.0f;
float hitRadius = 0.02f;

void processInput(GLFWwindow* window, float dt) {
    static bool pressed = false;

    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
        if (!pressed) {
            isWalkingMode = !isWalkingMode;
            pressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_RELEASE) {
        pressed = false;
    }

    if (!isWalkingMode) return;

    float speed = 0.4f * dt;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        offsetY += speed;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        offsetY -= speed;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        offsetX -= speed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        offsetX += speed;

    offsetX = std::clamp(offsetX, 0.0f, 1.0f);
    offsetY = std::clamp(offsetY, 0.0f, 1.0f);
}


// ---------- display ----------
void createQuad(unsigned& VAO) {
    float vertices[] = {
        // pos     // tex
        -1, -1,    0, 0,
         1, -1,    1, 0,
         1,  1,    1, 1,
        -1,  1,    0, 1
    };

    unsigned VBO, EBO;
    unsigned indices[] = { 0,1,2, 2,3,0 };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

// ---------- pin ----------
void createSmallQuad(unsigned& VAO) {
    float vertices[] = {
        -1, -1,  0,0,
         1, -1,  1,0,
         1,  1,  1,1,
        -1,  1,  0,1
    };

    unsigned VBO, EBO;
    unsigned indices[] = { 0,1,2,2,3,0 };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

Point screenToTexture(float mouseX, float mouseY, int w, int h) {
    float nx = mouseX / w;
    float ny = 1.0f - mouseY / h;
    return { nx, ny };
}

void recomputeDistance() {
    totalDistance = 0.0f;

    for (int i = 1; i < (int)measurePoints.size(); i++) {
        float dx = measurePoints[i].x - measurePoints[i - 1].x;
        float dy = measurePoints[i].y - measurePoints[i - 1].y;
        totalDistance += sqrt(dx * dx + dy * dy);
    }

    cout << "Total distance = " << totalDistance << endl;
}

void drawLines() {
    if (measurePoints.size() < 2) return;

    vector<float> verts;

    const int segments = 20;

    for (int i = 1; i < measurePoints.size(); i++) {
        Point a = measurePoints[i - 1];
        Point b = measurePoints[i];

        for (int s = 0; s < segments; s += 2) {
            float t0 = (float)s / segments;
            float t1 = (float)(s + 1) / segments;

            float x0 = (a.x + (b.x - a.x) * t0) * 2 - 1;
            float y0 = (a.y + (b.y - a.y) * t0) * 2 - 1;
            float x1 = (a.x + (b.x - a.x) * t1) * 2 - 1;
            float y1 = (a.y + (b.y - a.y) * t1) * 2 - 1;

            verts.push_back(x0);
            verts.push_back(y0);
            verts.push_back(x1);
            verts.push_back(y1);
        }
    }

    unsigned VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glUseProgram(0);
    glLineWidth(3.0f);
    glColor3f(1, 1, 1);
    glDrawArrays(GL_LINES, 0, verts.size() / 2);

    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
}

void drawPoints(unsigned shader, unsigned quadVAO, unsigned texture) {
    glUseProgram(shader);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);

    for (auto& p : measurePoints) {
        float x = p.x * 2.0f - 1.0f;
        float y = p.y * 2.0f - 1.0f;

        glUniform2f(glGetUniformLocation(shader, "uPos"), x, y);
        glUniform2f(glGetUniformLocation(shader, "uSize"), 0.05f, 0.08f);

        glBindVertexArray(quadVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    cout << "CLICK EVENT!\n";
    if (isWalkingMode) return; 

    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        double mx, my;
        glfwGetCursorPos(window, &mx, &my);

        int w, h;
        glfwGetWindowSize(window, &w, &h);

        Point p = screenToTexture((float)mx, (float)my, w, h);

        // check points
        for (int i = 0; i < (int)measurePoints.size(); i++) {
            float dx = p.x - measurePoints[i].x;
            float dy = p.y - measurePoints[i].y;

            if (dx * dx + dy * dy < hitRadius * hitRadius) {
                measurePoints.erase(measurePoints.begin() + i, measurePoints.end());
                recomputeDistance();
                return;
            }
        }

        measurePoints.push_back(p);
        recomputeDistance();
    }
}
void initText()
{
    textShader = createShader("text.vert", "text.frag");

    glGenVertexArrays(1, &textVAO);
    glGenBuffers(1, &textVBO);

    glBindVertexArray(textVAO);
    glBindBuffer(GL_ARRAY_BUFFER, textVBO);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), 0);
    glEnableVertexAttribArray(0);
}

void drawText(float x, float y, const char* text, int screenW, int screenH)
{
    char buffer[99999];
    int quads = stb_easy_font_print(x, y, (char*)text, NULL, buffer, sizeof(buffer));

    std::vector<float> verts;
    verts.reserve(quads * 12);

    float* p = (float*)buffer;

    for (int i = 0; i < quads; i++)
    {
        float x1 = p[0], y1 = p[1];
        float x2 = p[4], y2 = p[5];
        float x3 = p[8], y3 = p[9];
        float x4 = p[12], y4 = p[13];
        p += 16;

        verts.insert(verts.end(), { x1, y1, x2, y2, x3, y3 });
        verts.insert(verts.end(), { x1, y1, x3, y3, x4, y4 });
    }

    glUseProgram(textShader);
    glUniform2f(glGetUniformLocation(textShader, "uScreenSize"), screenW, screenH);
    glUniform3f(glGetUniformLocation(textShader, "uColor"), 0.0f, 0.0f, 0.0f);


    glBindVertexArray(textVAO);
    glBindBuffer(GL_ARRAY_BUFFER, textVBO);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_DYNAMIC_DRAW);

    glDrawArrays(GL_TRIANGLES, 0, verts.size() / 2);
}

int main() {

    // --- GLFW + CONTEXT ---
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Mapa", NULL, NULL);
    if (!window) return -1;
    glfwMakeContextCurrent(window);

    glfwSetMouseButtonCallback(window, mouse_button_callback);

    if (glewInit() != GLEW_OK) return -1;

    // viewport
    int fbw, fbh;
    glfwGetFramebufferSize(window, &fbw, &fbh);
    glViewport(0, 0, fbw, fbh);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // --- Cursor ---
    cursor = loadImageToCursor("Resources/cursor.png");
    glfwSetCursor(window, cursor);

    // --- Load Textures ---
    mapTex = loadImageToTexture("Resources/mapbig1.png");
    pinTex = loadImageToTexture("Resources/pin.png");

    // --- Load Shaders ---
    unsigned mapShader = createShader("map.vert", "map.frag");
    unsigned pinShader = createShader("pin.vert", "pin.frag");

    initText();

    // --- Create Geometry ---
    unsigned quadVAO;
    createQuad(quadVAO);

    unsigned pinVAO;
    createSmallQuad(pinVAO);

    glUseProgram(mapShader);
    glUniform1i(glGetUniformLocation(mapShader, "uMap"), 0);

    glUseProgram(pinShader);
    glUniform1i(glGetUniformLocation(pinShader, "uPin"), 0);

    float last = glfwGetTime();

    // ========================= MAIN LOOP =========================
    while (!glfwWindowShouldClose(window)) {
        const double TARGET_FPS = 75.0;
        const double TARGET_FRAME_TIME = 1.0 / TARGET_FPS;

        static double lastFrameTime = glfwGetTime();
        double now = glfwGetTime();
        double frameTime = now - lastFrameTime;

        if (frameTime < TARGET_FRAME_TIME) {
            double waitTime = TARGET_FRAME_TIME - frameTime;
            while (glfwGetTime() - lastFrameTime < TARGET_FRAME_TIME) {
            }
            now = glfwGetTime();
            frameTime = now - lastFrameTime;
        }

        lastFrameTime = now;
        float dt = (float)frameTime;

        processInput(window, dt);

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // ---------- DRAW MAP ----------
        glUseProgram(mapShader);

        if (isWalkingMode) {
            glUniform2f(glGetUniformLocation(mapShader, "uOffset"), offsetX, offsetY);
            glUniform1f(glGetUniformLocation(mapShader, "uZoom"), zoom);
        }
        else {
            glUniform2f(glGetUniformLocation(mapShader, "uOffset"), 0.5f, 0.5f);
            glUniform1f(glGetUniformLocation(mapShader, "uZoom"), 1.0f);
        }

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, mapTex);

        glBindVertexArray(quadVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // ---------- MEASUREMENT MODE ----------
        if (!isWalkingMode) {
            drawLines();
            drawPoints(pinShader, pinVAO, pinTex);

        }

        // ---------- PIN IN CENTER ----------
        glUseProgram(pinShader);
        glUniform2f(glGetUniformLocation(pinShader, "uPos"), 0.0f, 0.0f);
        glUniform2f(glGetUniformLocation(pinShader, "uSize"), 0.1f, 0.1f);

        glBindTexture(GL_TEXTURE_2D, pinTex);
        glBindVertexArray(pinVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // ---------- SWAP / POLL ----------
        int screenW, screenH;
        glfwGetWindowSize(window, &screenW, &screenH);
        glUseProgram(textShader);
        glDisable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        if (isWalkingMode) {
            drawText(10, 20, "MODE: WALK", screenW, screenH);
        }
        else {
            char distText[64];
            sprintf_s(distText, sizeof(distText), "MODE: DISTANCE | total = %.2f", totalDistance);

            drawText(10, 20, distText, screenW, screenH);
        }
        glfwSwapBuffers(window);
        glfwPollEvents();
    }


    glfwTerminate();
    return 0;
}
