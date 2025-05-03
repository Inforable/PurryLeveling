#ifndef TEXTURE_LOADER_H
#define TEXTURE_LOADER_H

#include <GL/glew.h>
#include <string>

// Loads a texture from file and returns the OpenGL texture ID.
// Returns 0 on failure.
GLuint LoadTextureFromFile(const std::string& filename);

#endif // TEXTURE_LOADER_H