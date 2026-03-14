#include <stdio.h>
#include <stdlib.h>
#include <glad/glad.h>
#define RGFW_OPENGL
#define RGFW_PRINT_ERRORS
#define RGFW_DEBUG
#define RGFW_IMPLEMENTATION
#include <RGFW.h>
#include <linmath.h>

#include "types.h"
#define SHADER_IO_IMPLEMENTATION
#include "shader_io.h"

f32 Triangle[3][8] = {
    {-0.5f, -0.5f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f},
    { 0.0f,  0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f},
    { 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f}
};

void resize_callback(RGFW_window *win, i32 w, i32 h){
    (void) win;
    glViewport(0, 0, w, h);
    printf("current res: %d * %d\n", w, h);
}

int main(void){
    i8 error = 0;
    RGFW_event event;
    RGFW_glHints *hints = RGFW_getGlobalHints_OpenGL();
    hints->major = 3;
    hints->minor = 3;
    RGFW_setGlobalHints_OpenGL(hints);

    RGFW_window *window = RGFW_createWindow(
        "Hi!",
        0,
        0,
        800,
        600,
        RGFW_windowOpenGL | RGFW_windowTransparent | RGFW_windowCenter | RGFW_windowFocusOnShow | RGFW_windowNoResize
    );
    RGFW_window_makeCurrentContext_OpenGL(window);
    if(!gladLoadGLLoader((GLADloadproc)RGFW_getProcAddress_OpenGL)){
        printf("Cannot load GL functions with GLAD!\n");
        exit(-1);
    }
    RGFW_window_swapInterval_OpenGL(window, 1);
    glViewport(0, 0, 800, 600);
    RGFW_setWindowResizedCallback(resize_callback);
    RGFW_window_setExitKey(window, RGFW_escape);

    const GLubyte *version = glGetString(GL_VERSION);
    printf("OpenGL Version: %s\n", version);

    glEnable(GL_DEPTH_TEST);
    u32 VAO, VBO, shader = 0;
    error = load_shaders(&shader, (const char*)"assets/vertex.glsl", (const char*)"assets/frag.glsl");
    if(error < 0){
        glClearColor(0.0f, 1.0f, 0.0f, 1.0f);
    }
    else {
        glClearColor(0.125f, 0.125f, 0.125f, 0.125f);
    }

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Triangle), Triangle, GL_STATIC_DRAW);

    {
        const GLuint pos_loc = 0, col_loc = 1;
        glVertexAttribPointer(pos_loc, 4, GL_FLOAT, GL_FALSE, 8 * sizeof(f32), (void*)0);
        glEnableVertexAttribArray(pos_loc);
        glVertexAttribPointer(col_loc, 4, GL_FLOAT, GL_FALSE, 8 * sizeof(f32), (void*)(4 * sizeof(f32)));
        glEnableVertexAttribArray(col_loc);
    }

    while(!RGFW_window_shouldClose(window)){
        while(RGFW_window_checkEvent(window, &event)){
            if(event.type == RGFW_quit) break;
            if(RGFW_isKeyPressed(RGFW_r)){
                error = reload_shaders(&shader, (const char*)"assets/shaders/vertex.glsl", (const char*)"assets/shaders/frag.glsl");
                if(error < 0){
                    glClearColor(0.0f, 1.0f, 0.0f, 1.0f);
                }
                else {
                    glClearColor(0.125f, 0.125f, 0.125f, 0.125f);
                }
            }
        }
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        if(error >= 0){
            glUseProgram(shader);
            glBindVertexArray(VAO);
            glDrawArrays(GL_TRIANGLES, 0, 3);
        }
        RGFW_window_swapBuffers_OpenGL(window);
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shader);
    RGFW_window_close(window);
    return 0;
}
