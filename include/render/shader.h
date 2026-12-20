#ifndef SHADER_H
#define SHADER_H

/* compile and link the two shader files; returns the program id, 0 on failure */
unsigned int shader_load(const char *vert_path, const char *frag_path);

#endif
