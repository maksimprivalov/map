#include "../Header/Util.h"

#define _CRT_SECURE_NO_WARNINGS
#include <fstream>
#include <sstream>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "../Header/stb_image.h"
using namespace std;

int endProgram(std::string message) {
    std::cout << message << std::endl;
    glfwTerminate();
    return -1;
}


unsigned int compileShader(GLenum type, const char* source)
{
    std::ifstream file(source);
    std::stringstream ss;

    if (file.is_open()) {
        ss << file.rdbuf();
        file.close();
        std::cout << "Uspjesno procitao fajl sa putanje \"" << source << "\"!" << std::endl;
    }
    else {
        std::cout << "Greska pri citanju fajla sa putanje \"" << source << "\"!" << std::endl;
    }

    std::string code = ss.str();
    const char* src = code.c_str();

    unsigned shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, NULL);
    glCompileShader(shader);

    int success;
    char infoLog[512];

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cout << ((type == GL_VERTEX_SHADER) ? "VERTEX" : "FRAGMENT")
            << " sejder ima gresku! \n"
            << infoLog << std::endl;
    }

    return shader;
}

unsigned int createShader(const char* vsSource, const char* fsSource)
{
    unsigned int program = glCreateProgram();

    unsigned int vShader = compileShader(GL_VERTEX_SHADER, vsSource);
    unsigned int fShader = compileShader(GL_FRAGMENT_SHADER, fsSource);

    glAttachShader(program, vShader);
    glAttachShader(program, fShader);

    glLinkProgram(program);

    int success;
    char infoLog[512];

    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        std::cout << "Objedinjeni sejder ima gresku!\n" << infoLog << std::endl;
    }

    glDeleteShader(vShader);
    glDeleteShader(fShader);

    return program;
}



unsigned loadImageToTexture(const char* filePath)
{
    stbi_set_flip_vertically_on_load(true);

    int w, h, orig_ch;
    unsigned char* data = stbi_load(filePath, &w, &h, &orig_ch, STBI_rgb_alpha);

    if (!data) {
        cout << "ERROR loading image: " << filePath << endl;
        return 0;
    }

    cout << "Loaded: " << filePath << " (" << w << "x" << h << ", forced RGBA)" << endl;

    GLuint tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glGenerateMipmap(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, 0);
    stbi_image_free(data);

    return tex;
}


GLFWcursor* loadImageToCursor(const char* filePath)
{
    int w, h, channels;
    unsigned char* data = stbi_load(filePath, &w, &h, &channels, 0);

    if (!data) {
        std::cout << "Kursor nije ucitan! Putanja: " << filePath << std::endl;
        return nullptr;
    }

    GLFWimage img;
    img.width = w;
    img.height = h;
    img.pixels = data;

    GLFWcursor* cursor = glfwCreateCursor(&img, w / 5, h / 5);

    stbi_image_free(data);
    return cursor;
}
