/* This renderer class will be the only interface into the openGL api,
 * and handle everything relating to the graphics api */

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include <graphics/renderer.h>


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




void _use(const struct Shader* shader) { 
    glUseProgram(shader->ID); 
}
void _setBool(const struct Shader* shader, const char* name, bool value) {
    glUniform1i(glGetUniformLocation(shader->ID, name), (int)value); 
}
void _setInt(const struct Shader *shader, const char* name, int value) { 
    glUniform1i(glGetUniformLocation(shader->ID, name), value); 
}
void _setFloat(const struct Shader *shader, const char* name, float value) { 
    glUniform1f(glGetUniformLocation(shader->ID, name), value); 
}

void checkCompileErrors(unsigned int shader, enum ErrorType type)
{
    int success;
    char infoLog[1024];
    if (type != PROGRAM)
    {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            glGetShaderInfoLog(shader, 1024, NULL, infoLog);
            printf("ERROR::SHADER_COMPILATION_ERROR of type: %s\n %s\n", TO_STRING(type), infoLog);
        }
    }
    else
    {
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success)
        {
            glGetProgramInfoLog(shader, 1024, NULL, infoLog);
            printf("ERROR::PROGRAM_LINKING_ERROR of type: %s\n%s\n", TO_STRING(type), infoLog);
        }
    }
}


void init_shader(struct Shader *shader, const char* vertexShader, const char* fragmentShader) {
        shader->use = _use;
        shader->setBool = _setBool;
        shader->setInt = _setInt;
        shader->setFloat= _setFloat;

        unsigned int vertex, fragment;
        // vertex shader
        vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &vertexShader, NULL);
        glCompileShader(vertex);
        checkCompileErrors(vertex, VERTEX); 
        // fragment Shader
        fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &fragmentShader, NULL);
        glCompileShader(fragment);
        checkCompileErrors(fragment, FRAGMENT);
        // shader Program
        shader->ID = glCreateProgram();
        glAttachShader(shader->ID, vertex);
        glAttachShader(shader->ID, fragment);
        glLinkProgram(shader->ID);
        checkCompileErrors(shader->ID, PROGRAM);
        // delete the shaders as they're linked into our program now and no longer necessary
        glDeleteShader(vertex);
        glDeleteShader(fragment);
}


void init_shader_with_filepath(struct Shader *shader, const char* vertexPath, const char* fragmentPath) {

}


bool RendererWindowShouldClose(struct Renderer *renderer) {
    return glfwWindowShouldClose(renderer->window);
}


void calculateDisplayTexture(struct Renderer *renderer, int screenWidth, int screenHeight) {
    float windowAspect = (float)screenWidth/ (float)screenHeight;

    float quadWidth;
    float quadHeight;

    if (windowAspect > GBAAspectRatio)
    {
        // Window is wider than the texture.
        quadHeight = 2.0f;
        quadWidth  = quadHeight * GBAAspectRatio / windowAspect;
    }
    else
    {
        // Window is taller than the texture.
        quadWidth  = 2.0f;
        quadHeight = quadWidth * windowAspect / GBAAspectRatio;
    }

    renderer->displayTextureVertices[0] = -quadWidth / 2;
    renderer->displayTextureVertices[1] = -quadHeight / 2;
    renderer->displayTextureVertices[4] = quadWidth / 2;
    renderer->displayTextureVertices[5] = -quadHeight / 2;
    renderer->displayTextureVertices[8] = quadWidth / 2;
    renderer->displayTextureVertices[9] = quadHeight / 2;
    renderer->displayTextureVertices[12] = -quadWidth / 2;
    renderer->displayTextureVertices[13] = quadHeight / 2;

}


void _framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);

    struct Renderer* renderer = (struct Renderer*)glfwGetWindowUserPointer(window);

    calculateDisplayTexture(renderer, width, height);

    renderer->updateDisplay(renderer);
}


void _updateDisplay(struct Renderer *renderer) {
    uint32_t texture = renderer->displayTexture;
    glBindTexture(GL_TEXTURE_2D, texture); 
    // Replaces a 64x64 sub-region starting at offset (x=0, y=0)
    glTexSubImage2D(
        GL_TEXTURE_2D,   // Texture target
        0,               // Mipmap level
        0, 0,            // X and Y offsets inside the texture
        GBAResolutionX, GBAResolutionY,          
        GL_RGBA,         
        GL_UNSIGNED_SHORT_5_5_5_1,
        (void*)renderer->pixelData 
    );

    glBindBuffer(GL_ARRAY_BUFFER, renderer->vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(renderer->displayTextureVertices), renderer->displayTextureVertices, GL_STATIC_DRAW);
}


void _renderScreen(struct Renderer *renderer) {
    // render
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // make sure displayTexture is binded 
    glBindTexture(GL_TEXTURE_2D, renderer->displayTexture);

    // render container
    renderer->shader.use(&renderer->shader);
    glBindVertexArray(renderer->vao);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_BYTE, 0);

    // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
    // -------------------------------------------------------------------------------
    glfwSwapBuffers(renderer->window);
    glfwPollEvents();
}



int init_renderer(struct Renderer *renderer) {
    memset(renderer, 0, sizeof(struct Renderer));

    renderer->pixelData = calloc(0, GBAPixelCount);
    if (renderer->pixelData == NULL) {
        perror("init_renderer");
        return -1;
    }

    renderer->updateDisplay = _updateDisplay;
    renderer->renderScreen = _renderScreen;

    // 1. Initialize GLFW
    if (!glfwInit()) {
        fprintf(stderr, "init_renderer: failed to initialize GLFW\n");
        return -1;
    }


    // Configure GLFW for OpenGL 3.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // Required for macOS
#endif

    // 2. Create the Window
    renderer->window = glfwCreateWindow(DefaultWindowWidth, DefaultWindowHeight, "OpenGL Boilerplate", NULL, NULL);
    if (!renderer->window) {
        fprintf(stderr, "init_renderer: failed to create glfw window\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(renderer->window);
    glfwSetWindowUserPointer(renderer->window, (void*)renderer);
    glfwSetFramebufferSizeCallback(renderer->window, _framebuffer_size_callback);

    // 3. Load OpenGL Function Pointers via GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        fprintf(stderr, "init_renderer: failed to initailize GLAD\n");
        return -1;
    }

    for (int i = 0; i < 16;i++) {
        renderer->displayTextureVertices[i] = vertices[i];
    }
    calculateDisplayTexture(renderer, DefaultWindowWidth, DefaultWindowHeight);


    init_shader(&renderer->shader, DEFAULT_VERTEX_SHADER, DEFAULT_FRAGMENT_SHADER);
    glGenVertexArrays(1, &renderer->vao);
    glGenBuffers(1, &renderer->vbo);
    glGenBuffers(1, &renderer->ebo);

    glBindVertexArray(renderer->vao);

    glBindBuffer(GL_ARRAY_BUFFER, renderer->vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(renderer->displayTextureVertices), renderer->displayTextureVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, renderer->ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    // position attribute
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);


    uint32_t texture;
    glGenTextures(1, &texture);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture); 
    // set the texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	// set texture wrapping to GL_REPEAT (default wrapping method)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    // load image, create texture and generate mipmaps

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB5_A1, GBAResolutionX, GBAResolutionY, 0, GL_RGBA, GL_UNSIGNED_SHORT_5_5_5_1, renderer->pixelData);

    renderer->shader.setInt(&renderer->shader, "texture1", 0);

    renderer->displayTexture = texture;

    return 0;
}


void destroy_renderer(struct Renderer *renderer) {
    free(renderer->pixelData);
    glfwDestroyWindow(renderer->window);
    glfwTerminate();
}




// // Function to process user input
// void _processInput(GLFWwindow* window) {
//     if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
//         glfwSetWindowShouldClose(window, true);
//     }
// }




