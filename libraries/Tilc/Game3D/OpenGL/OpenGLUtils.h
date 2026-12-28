#pragma once
#include <string>
#include "Tilc/DllGlobals.h"

namespace Tilc
{
    namespace Game3D
    {
        namespace OpenGL
        {
            DECLSPEC void PrintOpenGLError(const std::string& PrefixString);
            DECLSPEC void PrintGLVersionInfo();
        }
    }
}
