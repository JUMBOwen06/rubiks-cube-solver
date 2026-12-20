#include <stdio.h>
#include <stdlib.h>
#include <glad/gl.h>
#include "render/shader.h"

/* whole file as a string, NULL on failure; caller frees */
static char *read_file(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "Cannot open %s (run from the repo root)\n", path);
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    rewind(f);

    char *text = size < 0 ? NULL : malloc((size_t)size + 1);
    if (text) text[fread(text, 1, (size_t)size, f)] = '\0';
    else fprintf(stderr, "Cannot read %s\n", path);
    fclose(f);
    return text;
}

/* returns the shader id, 0 on failure */
static GLuint compile(GLenum type, const char *path) {
    char *source = read_file(path);
    if (!source) return 0;

    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, (const char *const *)&source, NULL);
    glCompileShader(shader);
    free(source);

    GLint ok;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetShaderInfoLog(shader, sizeof log, NULL, log);
        fprintf(stderr, "%s: %s\n", path, log);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

unsigned int shader_load(const char *vert_path, const char *frag_path) {
    GLuint vert = compile(GL_VERTEX_SHADER, vert_path);
    GLuint frag = compile(GL_FRAGMENT_SHADER, frag_path);
    GLuint program = 0;

    if (vert && frag) {
        program = glCreateProgram();
        glAttachShader(program, vert);
        glAttachShader(program, frag);
        glLinkProgram(program);

        GLint ok;
        glGetProgramiv(program, GL_LINK_STATUS, &ok);
        if (!ok) {
            char log[512];
            glGetProgramInfoLog(program, sizeof log, NULL, log);
            fprintf(stderr, "Shader link failed: %s\n", log);
            glDeleteProgram(program);
            program = 0;
        }
    }
    /* the linked program keeps its own copy; deleting 0 does nothing */
    glDeleteShader(vert);
    glDeleteShader(frag);
    return program;
}
