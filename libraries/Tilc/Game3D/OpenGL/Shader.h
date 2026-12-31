#pragma once

#include "Tilc/configure.h"

#include "Tilc/configure.h"
#include "Tilc/OpenGL.h"
#include <glm/glm.hpp>
#include <string>
#include <map>

#include "SDL3/SDL_log.h"
#include "Tilc/DllGlobals.h"
#include "Tilc/Utils/Vector.h"


namespace Tilc::Game3D::OpenGL
{
    using TNameToLocation = std::map<std::string, GLint>;
    using TShaderItemsLocations = std::map<GLuint, TNameToLocation>;

    class DECLSPEC TPipeline
    {
    public:
        GLuint m_VertexShader = 0;
        GLuint m_GeometryShader = 0;
        GLuint m_FragmentShader = 0;
        GLuint m_ComputeShader = 0;
        GLuint m_Pipeline = 0;
        TShaderItemsLocations m_UniformLocations;

        TPipeline(const char* VertexPathOrData = nullptr, const char* FragmentPathOrData = nullptr, const char* GeometryPathOrData = nullptr);
        TPipeline(const std::string& VertexPathOrData, const std::string& FragmentPathOrData, const std::string& GeometryPathOrData);
        ~TPipeline();

        void Load(const char* VertexPathOrData, const char* FragmentPathOrData, const char* GeometryPathOrData = nullptr);
        void Reload(const char* VertexPathOrData, const char* FragmentPathOrData, const char* GeometryPathOrData = nullptr);
        void LoadComputeShader(const char* PathOrData);
        void Destroy();

        // activate the shader
        // ------------------------------------------------------------------------
        void Bind()
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(m_Pipeline);
#else
            glBindProgramPipeline(m_Pipeline);
#endif
        }

        // deactivate the shader
        // ------------------------------------------------------------------------
        void Unbind()
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(0);
#else
            glBindProgramPipeline(0);
#endif
        }

        void AddUniform(const std::string_view uniform)
        {
            if (m_UniformLocations[m_Pipeline].find(uniform.data()) == m_UniformLocations[m_Pipeline].end())
            {
                m_UniformLocations[m_Pipeline].emplace(uniform.data(), glGetUniformLocation(m_Pipeline, uniform.data()));
            }
        }

        void AddUniforms(const std::initializer_list<std::string_view> uniforms)
        {
            for (auto& u : uniforms)
            {
                AddUniform(u);
            }
        }

        void AddUniform(GLuint Shader, const std::string_view uniform)
        {
            if (m_UniformLocations[Shader].find(uniform.data()) == m_UniformLocations[Shader].end())
            {
                m_UniformLocations[Shader].emplace(uniform.data(), glGetUniformLocation(Shader, uniform.data()));
            }
            //SDL_Log("Added for shader %u: %s = %d\n", Shader, uniform.data(), m_UniformLocations[Shader][uniform.data()]);
        }

        void AddUniforms(GLuint Shader, const std::initializer_list<std::string_view> uniforms)
        {
            for (auto& u : uniforms)
            {
                AddUniform(Shader, u);
            }
        }

        GLint GetUniformLoc(GLuint Shader, const std::string& name) const
        {
            auto shaderIt = m_UniformLocations.find(Shader);
            if (shaderIt == m_UniformLocations.end())
                return -1;
            auto locIt = shaderIt->second.find(name);
            return (locIt != shaderIt->second.end()) ? locIt->second : -1;
        }

        // utility uniform functions
        // ------------------------------------------------------------------------
        void SetBool(GLuint Shader, const std::string& name, bool value)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniform1i(m_UniformLocations[Shader][name], (int)value);
#else
            glProgramUniform1i(Shader, m_UniformLocations[Shader][name], static_cast<int>(value));
#endif
        }
        // ------------------------------------------------------------------------
        void SetInt(GLuint Shader, const std::string& name, int value)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniform1i(m_UniformLocations[Shader][name], value);
#else
            glProgramUniform1i(Shader, m_UniformLocations[Shader][name], value);
#endif
        }
        // ------------------------------------------------------------------------
        void SetUInt(GLuint Shader, const std::string& name, unsigned int value)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniform1ui(m_UniformLocations[Shader][name], value);
#else
            glProgramUniform1ui(Shader, m_UniformLocations[Shader][name], value);
#endif
        }
        // ------------------------------------------------------------------------
        void SetFloat(GLuint Shader, const std::string& name, float value)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniform1f(m_UniformLocations[Shader][name], value);
#else
            glProgramUniform1f(Shader, m_UniformLocations[Shader][name], value);
#endif
        }
        // ------------------------------------------------------------------------
        void SetVec2(GLuint Shader, const std::string& name, const glm::vec2& value)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniform2fv(m_UniformLocations[Shader][name], 1, &value[0]);
#else
            glProgramUniform2fv(Shader, m_UniformLocations[Shader][name], 1, &value[0]);
#endif
        }
        void SetVec2(GLuint Shader, const std::string& name, const Tilc::TVector2D<float>& value)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniform2fv(m_UniformLocations[Shader][name], 1, value.Coord);
#else
            glProgramUniform2fv(Shader, m_UniformLocations[Shader][name], 1, value.Coord);
#endif
        }
        void SetVec2(GLuint Shader, const std::string& name, float x, float y)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniform2f(m_UniformLocations[Shader][name], x, y);
#else
            glProgramUniform2f(Shader, m_UniformLocations[Shader][name], x, y);
#endif
        }
        // ------------------------------------------------------------------------
        void SetVec3(GLuint Shader, const std::string& name, const glm::vec3& value)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniform3fv(m_UniformLocations[Shader][name], 1, &value[0]);
#else
            glProgramUniform3fv(Shader, m_UniformLocations[Shader][name], 1, &value[0]);
#endif
        }
        void SetVec3(GLuint Shader, const std::string& name, const Tilc::TVector3D<float>& value)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniform3fv(m_UniformLocations[Shader][name], 1, value.Coord);
#else
            glProgramUniform3fv(Shader, m_UniformLocations[Shader][name], 1, value.Coord);
#endif
        }
        void SetVec3(GLuint Shader, const std::string& name, float x, float y, float z)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniform3f(m_UniformLocations[Shader][name], x, y, z);
#else
            glProgramUniform3f(Shader, m_UniformLocations[Shader][name], x, y, z);
#endif
        }
        // ------------------------------------------------------------------------
        void SetVec4(GLuint Shader, const std::string& name, const glm::vec4& value)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniform4fv(m_UniformLocations[Shader][name], 1, &value[0]);
#else
            glProgramUniform4fv(Shader, m_UniformLocations[Shader][name], 1, &value[0]);
#endif
        }
        void SetVec4(GLuint Shader, const std::string& name, const Tilc::TVector4D<float>& value)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniform4fv(m_UniformLocations[Shader][name], 1, value.Coord);
#else
            glProgramUniform4fv(Shader, m_UniformLocations[Shader][name], 1, value.Coord);
#endif
        }
        void SetVec4(GLuint Shader, const std::string& name, float x, float y, float z, float w)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniform4f(glGetUniformLocation(Shader, name.c_str()), x, y, z, w);
#else
            glProgramUniform4f(Shader, m_UniformLocations[Shader][name], x, y, z, w);
#endif
        }
        // ------------------------------------------------------------------------
        void SetMat2(GLuint Shader, const std::string& name, const glm::mat2& mat)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniformMatrix2fv(m_UniformLocations[Shader][name], 1, GL_FALSE, &mat[0][0]);
#else
            glProgramUniformMatrix2fv(Shader, m_UniformLocations[Shader][name], 1, GL_FALSE, &mat[0][0]);
#endif
        }
        void SetMat2(GLuint Shader, const std::string& name, const float* mat, bool Transpose = false)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniformMatrix2fv(m_UniformLocations[Shader][name], 1, Transpose, mat);
#else
            glProgramUniformMatrix2fv(Shader, m_UniformLocations[Shader][name], 1, Transpose, mat);
#endif
        }
        // ------------------------------------------------------------------------
        void SetMat3(GLuint Shader, const std::string& name, const glm::mat3& mat)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniformMatrix3fv(m_UniformLocations[Shader][name], 1, GL_FALSE, &mat[0][0]);
#else
            glProgramUniformMatrix3fv(Shader, m_UniformLocations[Shader][name], 1, GL_FALSE, &mat[0][0]);
#endif
        }
        void SetMat3(GLuint Shader, const std::string& name, const float* mat, bool Transpose = false)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniformMatrix3fv(m_UniformLocations[Shader][name], 1, Transpose, mat);
#else
            glProgramUniformMatrix3fv(Shader, m_UniformLocations[Shader][name], 1, Transpose, mat);
#endif
        }
        // ------------------------------------------------------------------------
        void SetMat4(GLuint Shader, const std::string& name, const glm::mat4& mat)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniformMatrix4fv(m_UniformLocations[Shader][name], 1, GL_FALSE, &mat[0][0]);
#else
            glProgramUniformMatrix4fv(Shader, m_UniformLocations[Shader][name], 1, GL_FALSE, &mat[0][0]);
#endif
        }
        void SetMat4(GLuint Shader, const std::string& name, const float* mat, bool Transpose = false)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniformMatrix4fv(m_UniformLocations[Shader][name], 1, Transpose, mat);
#else
            glProgramUniformMatrix4fv(Shader, m_UniformLocations[Shader][name], 1, Transpose, mat);
#endif
        }
        void SetMat4Array(GLuint Shader, const std::string& name, const float* mat, int count, bool Transpose = false)
        {
#if FORCE_OPENGL_ES == 1
            glUseProgram(Shader);
            glUniformMatrix4fv(m_UniformLocations[Shader][name], count, Transpose, mat);
#else
            glProgramUniformMatrix4fv(Shader, m_UniformLocations[Shader][name], count, Transpose, mat);
#endif
        }
    };

    GLuint DECLSPEC CompileShader(const GLchar* SourceCode, GLenum Stage, const std::string& CompilationMessage);
}
