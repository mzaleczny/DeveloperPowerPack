#pragma once
#include <string>
#include "Tilc/DllGlobals.h"

namespace Tilc
{
    namespace Graphics
    {
        namespace OpenGL
        {
            DECLSPEC void PrintOpenGLError(const std::string& PrefixString);
            DECLSPEC void PrintGLVersionInfo();
        }
    }
}
