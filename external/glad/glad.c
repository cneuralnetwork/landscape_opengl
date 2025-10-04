#include "glad/glad.h"
#include <GLFW/glfw3.h>

// Function pointer definitions
void (APIENTRY *glClear)(GLbitfield mask);
void (APIENTRY *glClearColor)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
void (APIENTRY *glEnable)(GLenum cap);
void (APIENTRY *glDisable)(GLenum cap);
void (APIENTRY *glCullFace)(GLenum mode);
void (APIENTRY *glFrontFace)(GLenum mode);
void (APIENTRY *glViewport)(GLint x, GLint y, GLsizei width, GLsizei height);
void (APIENTRY *glDrawElements)(GLenum mode, GLsizei count, GLenum type, const void *indices);
void (APIENTRY *glDrawArrays)(GLenum mode, GLint first, GLsizei count);

// Buffer functions
void (APIENTRY *glGenBuffers)(GLsizei n, GLuint *buffers);
void (APIENTRY *glBindBuffer)(GLenum target, GLuint buffer);
void (APIENTRY *glBufferData)(GLenum target, GLsizeiptr size, const void *data, GLenum usage);
void (APIENTRY *glDeleteBuffers)(GLsizei n, const GLuint *buffers);

// VAO functions
void (APIENTRY *glGenVertexArrays)(GLsizei n, GLuint *arrays);
void (APIENTRY *glBindVertexArray)(GLuint array);
void (APIENTRY *glDeleteVertexArrays)(GLsizei n, const GLuint *arrays);
void (APIENTRY *glEnableVertexAttribArray)(GLuint index);
void (APIENTRY *glVertexAttribPointer)(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer);

// Shader functions
GLuint (APIENTRY *glCreateShader)(GLenum type);
void (APIENTRY *glShaderSource)(GLuint shader, GLsizei count, const GLchar *const*string, const GLint *length);
void (APIENTRY *glCompileShader)(GLuint shader);
void (APIENTRY *glGetShaderiv)(GLuint shader, GLenum pname, GLint *params);
void (APIENTRY *glGetShaderInfoLog)(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog);
void (APIENTRY *glDeleteShader)(GLuint shader);

// Program functions
GLuint (APIENTRY *glCreateProgram)(void);
void (APIENTRY *glAttachShader)(GLuint program, GLuint shader);
void (APIENTRY *glLinkProgram)(GLuint program);
void (APIENTRY *glGetProgramiv)(GLuint program, GLenum pname, GLint *params);
void (APIENTRY *glGetProgramInfoLog)(GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog);
void (APIENTRY *glUseProgram)(GLuint program);
void (APIENTRY *glDeleteProgram)(GLuint program);

// Uniform functions
GLint (APIENTRY *glGetUniformLocation)(GLuint program, const GLchar *name);
void (APIENTRY *glUniform1i)(GLint location, GLint v0);
void (APIENTRY *glUniform1f)(GLint location, GLfloat v0);
void (APIENTRY *glUniform3f)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
void (APIENTRY *glUniform3fv)(GLint location, GLsizei count, const GLfloat *value);
void (APIENTRY *glUniformMatrix4fv)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);

// Texture functions
void (APIENTRY *glGenTextures)(GLsizei n, GLuint *textures);
void (APIENTRY *glBindTexture)(GLenum target, GLuint texture);
void (APIENTRY *glTexImage2D)(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels);
void (APIENTRY *glTexParameteri)(GLenum target, GLenum pname, GLint param);
void (APIENTRY *glActiveTexture)(GLenum texture);
void (APIENTRY *glDeleteTextures)(GLsizei n, const GLuint *textures);
void (APIENTRY *glGenerateMipmap)(GLenum target);

int gladLoadGL(void) {
    return gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
}

int gladLoadGLLoader(GLADloadproc load) {
    if (load == NULL) {
        return 0;
    }
    
    // Load OpenGL function pointers
    glClear = (void (APIENTRY *)(GLbitfield))load("glClear");
    glClearColor = (void (APIENTRY *)(GLfloat, GLfloat, GLfloat, GLfloat))load("glClearColor");
    glEnable = (void (APIENTRY *)(GLenum))load("glEnable");
    glDisable = (void (APIENTRY *)(GLenum))load("glDisable");
    glCullFace = (void (APIENTRY *)(GLenum))load("glCullFace");
    glFrontFace = (void (APIENTRY *)(GLenum))load("glFrontFace");
    glViewport = (void (APIENTRY *)(GLint, GLint, GLsizei, GLsizei))load("glViewport");
    glDrawElements = (void (APIENTRY *)(GLenum, GLsizei, GLenum, const void *))load("glDrawElements");
    glDrawArrays = (void (APIENTRY *)(GLenum, GLint, GLsizei))load("glDrawArrays");
    
    // Buffer functions
    glGenBuffers = (void (APIENTRY *)(GLsizei, GLuint *))load("glGenBuffers");
    glBindBuffer = (void (APIENTRY *)(GLenum, GLuint))load("glBindBuffer");
    glBufferData = (void (APIENTRY *)(GLenum, GLsizeiptr, const void *, GLenum))load("glBufferData");
    glDeleteBuffers = (void (APIENTRY *)(GLsizei, const GLuint *))load("glDeleteBuffers");
    
    // VAO functions
    glGenVertexArrays = (void (APIENTRY *)(GLsizei, GLuint *))load("glGenVertexArrays");
    glBindVertexArray = (void (APIENTRY *)(GLuint))load("glBindVertexArray");
    glDeleteVertexArrays = (void (APIENTRY *)(GLsizei, const GLuint *))load("glDeleteVertexArrays");
    glEnableVertexAttribArray = (void (APIENTRY *)(GLuint))load("glEnableVertexAttribArray");
    glVertexAttribPointer = (void (APIENTRY *)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void *))load("glVertexAttribPointer");
    
    // Shader functions
    glCreateShader = (GLuint (APIENTRY *)(GLenum))load("glCreateShader");
    glShaderSource = (void (APIENTRY *)(GLuint, GLsizei, const GLchar *const*, const GLint *))load("glShaderSource");
    glCompileShader = (void (APIENTRY *)(GLuint))load("glCompileShader");
    glGetShaderiv = (void (APIENTRY *)(GLuint, GLenum, GLint *))load("glGetShaderiv");
    glGetShaderInfoLog = (void (APIENTRY *)(GLuint, GLsizei, GLsizei *, GLchar *))load("glGetShaderInfoLog");
    glDeleteShader = (void (APIENTRY *)(GLuint))load("glDeleteShader");
    
    // Program functions
    glCreateProgram = (GLuint (APIENTRY *)(void))load("glCreateProgram");
    glAttachShader = (void (APIENTRY *)(GLuint, GLuint))load("glAttachShader");
    glLinkProgram = (void (APIENTRY *)(GLuint))load("glLinkProgram");
    glGetProgramiv = (void (APIENTRY *)(GLuint, GLenum, GLint *))load("glGetProgramiv");
    glGetProgramInfoLog = (void (APIENTRY *)(GLuint, GLsizei, GLsizei *, GLchar *))load("glGetProgramInfoLog");
    glUseProgram = (void (APIENTRY *)(GLuint))load("glUseProgram");
    glDeleteProgram = (void (APIENTRY *)(GLuint))load("glDeleteProgram");
    
    // Uniform functions
    glGetUniformLocation = (GLint (APIENTRY *)(GLuint, const GLchar *))load("glGetUniformLocation");
    glUniform1i = (void (APIENTRY *)(GLint, GLint))load("glUniform1i");
    glUniform1f = (void (APIENTRY *)(GLint, GLfloat))load("glUniform1f");
    glUniform3f = (void (APIENTRY *)(GLint, GLfloat, GLfloat, GLfloat))load("glUniform3f");
    glUniform3fv = (void (APIENTRY *)(GLint, GLsizei, const GLfloat *))load("glUniform3fv");
    glUniformMatrix4fv = (void (APIENTRY *)(GLint, GLsizei, GLboolean, const GLfloat *))load("glUniformMatrix4fv");
    
    // Texture functions
    glGenTextures = (void (APIENTRY *)(GLsizei, GLuint *))load("glGenTextures");
    glBindTexture = (void (APIENTRY *)(GLenum, GLuint))load("glBindTexture");
    glTexImage2D = (void (APIENTRY *)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *))load("glTexImage2D");
    glTexParameteri = (void (APIENTRY *)(GLenum, GLenum, GLint))load("glTexParameteri");
    glActiveTexture = (void (APIENTRY *)(GLenum))load("glActiveTexture");
    glDeleteTextures = (void (APIENTRY *)(GLsizei, const GLuint *))load("glDeleteTextures");
    glGenerateMipmap = (void (APIENTRY *)(GLenum))load("glGenerateMipmap");
    
    return 1;
}
