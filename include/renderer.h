/* This renderer class will be the only interface into the openGL api,
 * and handle everything relating to the graphics api */

#pragma once

#include <GLFW/glfw3.h>

#include <stdbool.h>


#define DEFAULT_VERTEX_SHADER \
"#version 330 core\n" \
"layout (location = 0) in vec2 aPos;\n" \
"layout (location = 1) in vec2 aTexCoord;\n" \
"\n" \
"out vec2 TexCoord;\n" \
"\n" \
"void main()\n" \
"{\n" \
"	gl_Position = vec4(aPos, 0.0, 1.0);\n" \
"	TexCoord = vec2(aTexCoord.x, aTexCoord.y);\n" \
"}\n"

#define DEFAULT_FRAGMENT_SHADER \
"#version 330 core\n" \
"out vec4 FragColor;\n" \
"\n"\
"in vec2 TexCoord;\n" \
"\n"\
"/* texture sampler */\n" \
"uniform sampler2D texture1;\n" \
"\n"\
"void main()\n" \
"{\n" \
"	FragColor = texture(texture1, TexCoord);\n" \
"}\n"


#define STRINGIZE(x) #x
#define TO_STRING(STR) STRINGIZE(STR)

const int DefaultWindowWidth = 800;
const int DefaultWindowHeight = 600;

const int GBAResolutionX = 240;
const int GBAResolutionY = 160;
const int GBAPixelCount = GBAResolutionX * GBAResolutionY;
const float GBAAspectRatio = ((float)GBAResolutionX / (float)GBAResolutionY);

const float vertices[] = {
    // positions // texture coords
     1.0f,  1.0f, 1.0f, 1.0f, // top right
     1.0f, -1.0f, 1.0f, 0.0f, // bottom right
    -1.0f, -1.0f, 0.0f, 0.0f, // bottom left
    -1.0f,  1.0f, 0.0f, 1.0f  // top left 
};
const uint8_t indices[] = {  
    0, 1, 3, // first triangle
    1, 2, 3  // second triangle
};


struct Shader {
    unsigned int ID;

    void (*use)(const struct Shader *shader);
    // utility uniform functions
    // ------------------------------------------------------------------------
    void (*setBool)(const struct Shader *shader, const char* name, bool value);
    // ------------------------------------------------------------------------
    void (*setInt)(const struct Shader *shader, const char* name, int value);
    // ------------------------------------------------------------------------
    void (*setFloat)(const struct Shader *shader, const char* name, float value);
};

enum ErrorType {
    PROGRAM,
    VERTEX,
    FRAGMENT,
};

void checkCompileErrors(unsigned int shader, enum ErrorType type);
void init_shader(struct Shader *shader, const char* vertexShader, const char* fragmentShader);
void init_shader_with_filepath(struct Shader *shader, const char* vertexPath, const char* fragmentPath);

void _use(const struct Shader* shader);
void _setBool(const struct Shader* shader, const char* name, bool value);
void _setInt(const struct Shader *shader, const char* name, int value);
void _setFloat(const struct Shader *shader, const char* name, float value);




struct Renderer {
    GLFWwindow *window;
    struct Shader shader;
    uint32_t vbo, vao, ebo;
    uint32_t displayTexture; 
    float displayTextureVertices[16];

    uint16_t *pixelData;

    void (*updateDisplay)(struct Renderer *renderer);
    void (*renderScreen)(struct Renderer *renderer);
};

int init_renderer(struct Renderer *renderer);
void destroy_renderer(struct Renderer *renderer);
bool RendererWindowShouldClose(struct Renderer *renderer);
void calculateDisplayTexture(struct Renderer *renderer, int screenWidth, int screenHeight);

void _framebuffer_size_callback(GLFWwindow* window, int width, int height);
void _updateDisplay(struct Renderer *renderer);
void _renderScreen(struct Renderer *renderer);





// // Function to process user input
// void _processInput(GLFWwindow* window) {
//     if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
//         glfwSetWindowShouldClose(window, true);
//     }
// }




