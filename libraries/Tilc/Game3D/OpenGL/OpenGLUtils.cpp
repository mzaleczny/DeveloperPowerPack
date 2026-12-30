#include "Tilc/Game3D/OpenGL/OpenGLUtils.h"
#include <SDL3/SDL.h>
#include "Tilc/configure.h"
#include "Tilc/OpenGL.h"

void Tilc::Game3D::OpenGL::PrintOpenGLError(const std::string& PrefixString)
{
	GLenum GLErrorCode;
	while ((GLErrorCode = glGetError()) != GL_NO_ERROR)
	{
        std::string ErrorStr;

        switch (GLErrorCode) {
        case GL_INVALID_OPERATION:      ErrorStr = "INVALID_OPERATION";      break;
        case GL_INVALID_ENUM:           ErrorStr = "INVALID_ENUM";           break;
        case GL_INVALID_VALUE:          ErrorStr = "INVALID_VALUE";          break;
        case GL_OUT_OF_MEMORY:          ErrorStr = "OUT_OF_MEMORY";          break;
        case GL_INVALID_FRAMEBUFFER_OPERATION:  ErrorStr = "INVALID_FRAMEBUFFER_OPERATION";  break;
        }
		SDL_Log("%s OpenGL error %d: %s", PrefixString.c_str(), GLErrorCode, ErrorStr.c_str());
	}
}

void Tilc::Game3D::OpenGL::PrintGLVersionInfo()
{
	const GLubyte* Renderer = glGetString(GL_RENDERER);
	const GLubyte* Vendor = glGetString(GL_VENDOR);
	const GLubyte* Version = glGetString(GL_VERSION);
	const GLubyte* GLSL_Version = glGetString(GL_SHADING_LANGUAGE_VERSION);
	//const GLubyte* Extensions = glGetString(GL_EXTENSIONS);
	GLint Major, Minor;
	glGetIntegerv(GL_MAJOR_VERSION, &Major);
	glGetIntegerv(GL_MINOR_VERSION, &Minor);
	SDL_Log("GL Vendor: %s", Vendor);
	SDL_Log("GL Renderer: %s", Renderer);
	SDL_Log("GL Version (string): %s", Version);
	SDL_Log("GL Version (integer): %d.%d", Major, Minor);
	SDL_Log("GLSL Version: %s", GLSL_Version);
	//SDL_Log("GL Extensions: %s", Extensions);
}
