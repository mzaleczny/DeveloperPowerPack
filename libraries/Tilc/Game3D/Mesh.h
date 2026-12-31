#pragma once

#include "Tilc/configure.h"
#include "Tilc/OpenGL.h"
#include "Tilc/DllGlobals.h"
#include <Tilc/Game3D/OpenGL/Shader.h>
#include <Tilc/Utils/Types.h>
#include <Tilc/Utils/ExtString.h>
#include <vector>
#include <initializer_list>
#include <SDL3/SDL.h>

namespace Tilc::Game3D
{
	enum class EVertexComponent
	{
		EVC_None,
		EVC_Position,
		EVC_Color,
		EVC_TexCoord,
		EVC_Normal
	};

	struct DECLSPEC FVertexComponent
	{
		EVertexComponent m_Type = EVertexComponent::EVC_None;
		int m_ElemsCount = 0;
		int m_Location = -1;
		int m_StartIndexInStride = 0;
	};

	struct DECLSPEC FTextureBinding
	{
		int m_BindingUnit;
		GLuint m_Texture;
		Tilc::TExtString m_Type;
	};


	class TMesh;

	// Load mesh from model file using assimp library
	int DECLSPEC LoadMeshesFromFile(const std::string& ModelFileName, std::vector<TMesh*>& Meshes, Tilc::Game3D::OpenGL::TPipeline* Pipeline, bool ReverseTexturesOnYAxis = false);


	struct DECLSPEC TVertexDataElem
	{
		GLfloat m_DataElement;
	};
	struct DECLSPEC TVertexPos
	{
		union
		{
			GLfloat coords[3];
			struct
			{
				GLfloat x;
				GLfloat y;
				GLfloat z;
			};
		} m_Position;
	};
	struct DECLSPEC TVertexPosColor
	{
		union
		{
			GLfloat coords[3];
			struct
			{
				GLfloat x;
				GLfloat y;
				GLfloat z;
			};
		} m_Position;
		std::array<GLfloat, 3> m_Color;
	};

	struct DECLSPEC TVertexPosTex
	{
		union
		{
			GLfloat coords[3];
			struct
			{
				GLfloat x;
				GLfloat y;
				GLfloat z;
			};
		} m_Position;
		union
		{
			GLfloat coords[2];
			struct
			{
				GLfloat u;
				GLfloat v;
			};
		} m_TexCoord;
	};

	template <typename T>
	class DECLSPEC TVertexData : public std::vector<T>
	{
	public:
		TVertexData() = default;
		TVertexData(int VertexCount)
		{
			ResizeForElems(VertexCount);
		}
		template <typename VertexType>
		VertexType& VertexAt(size_t Index)
		{
			auto* Data = reinterpret_cast<VertexType*>(reinterpret_cast<char*>(this->data()) + Index * sizeof(VertexType));
			return *Data;
		}
		template <typename VertexType>
		void ResizeForElems(int VertexCount)
		{
			this->resize(VertexCount * sizeof(VertexType) / sizeof(T));
		}
	};

	class DECLSPEC TMesh
	{
	public:
		bool m_DoRender = true;
		bool m_Wireframe = false;

		// Pointer set from outside and managed (deleted) by external code
		Tilc::Game3D::OpenGL::TPipeline* m_Pipeline = nullptr;

		GLuint m_VAO = 0;
		GLuint m_VBO = 0;
		GLuint m_EBO = 0;
		int m_VertexCount = 0;
		int m_StrideElemsCount = 0;
		TVertexData<GLfloat> m_VertexData;
		TVertexData<Tilc::float16> m_VertexData16;
		std::vector<GLuint> m_IndexData;
		std::vector<GLubyte> m_IndexData8;
		std::vector<FVertexComponent> m_VertexComponents;
		std::vector<FTextureBinding> m_Textures;
		std::vector<GLuint> m_ExtraBuffers;
        // if m_AlphaValue foar Alpha uniform should be set within fragment shader
        bool m_UseAlpha = false;
        float m_Alpha = 1.0f;
        bool m_NeedRegenerateBuffers = false;
        int DiffuseTexturesCount = 0;
        int SpecularTexturesCount = 0;

		TMesh(Tilc::Game3D::OpenGL::TPipeline* Pipeline);
		virtual ~TMesh();
		inline void SetPipeline(Tilc::Game3D::OpenGL::TPipeline* Pipeline)
		{
			m_Pipeline = Pipeline;
		}
		// InstancesCount = 0 means that we use normal render call
		// InstancesCount > 0 menas that we use rednder instanced call
		virtual void Render(GLenum DrawType, bool UseEBO = true, int InstancesCount = 0);
        virtual void UpdateVertexArraysAndVAO(bool HalfFloat) {};
        template <typename T, typename U>
        void CreateVAOAndBuffers(int VertexCount);
		virtual void DeleteVAOAndBuffers();
		void SetWireframe(bool Wireframe)
		{
			m_Wireframe = Wireframe;
		}
		void SetStrideElemsCount(int StrideElemsCount)
		{
			m_StrideElemsCount = StrideElemsCount;
		}
		// Loads data structured in CW order
		void LoadUnitPlaneData16();
		void LoadUnitPlaneData();
		void LoadUnitCubeData16();
		void LoadUnitCubeData();
		void LoadRectangularPlaneData(int NumCellsX, int NumCellsZ, int Stride, float HalfSizeX, float HalfSizeZ);
		void LoadCircularPlaneData(int RadialSegments, int RingSegments, int Stride, float HalfSizeX, float HalfSizeZ);

		GLuint AddExtraBuffer();
		void FillBufferWithFloatVector(GLuint Buffer, const std::vector<float>& Data)
		{
#if FORCE_OPENGL_ES == 1
            glBindBuffer(GL_ARRAY_BUFFER, Buffer);
            glBufferData(GL_ARRAY_BUFFER, Data.size() * sizeof(float), Data.data(), GL_STATIC_DRAW);
#else
			glNamedBufferStorage(Buffer, Data.size() * sizeof(float), Data.data(), 0);
#endif
		}
        void PushTexturedShape(const std::initializer_list<float>& TexturedShapeData, const std::initializer_list<int>& TexturedShapeIndexData, int StartVertexIndex);
        void PushTexturedShape16(const std::initializer_list<float>& TexturedShapeData, const std::initializer_list<int8_t>& TexturedShapeIndexData, int StartVertexIndex);
        void PushTexturedShape(
            // 4 variables below set sprite position and size on screen
            float ShapeXonScreen, float ShapeYonScreen, float WidthOnScreen, float HeightOnScreen,
            // variable below states which image we want to extract from text file data
            int ImageIndexWithinTextureMap,
            const std::initializer_list<int>& TexturedShapeIndexData);
        void PushTexturedShape(
            // 4 variables below set sprite position and size on screen
            float ShapeXonScreen, float ShapeYonScreen, float WidthOnScreen, float HeightOnScreen,
            // variable below states which image we want to extract from text file data
            int ImageIndexWithinTextureMap);
        void PushTexturedShape(
            // 3 variables below set sprite position and size on screen, height is calculated proportionally based on width and original image within texture
            float ShapeXonScreen, float ShapeYonScreen, float WidthOnScreen,
            // variable below states which image we want to extract from text file data
            int ImageIndexWithinTextureMap);
        void PushTexturedShape16(
            // 4 variables below set sprite position and size on screen
            float ShapeXonScreen, float ShapeYonScreen, float WidthOnScreen, float HeightOnScreen,
            // variable below states which image we want to extract from text file data
            int ImageIndexWithinTextureMap,
            const std::initializer_list<int8_t>& TexturedShapeIndexData);
        void PushTexturedShape16(
            // 4 variables below set sprite position and size on screen
            float ShapeXonScreen, float ShapeYonScreen, float WidthOnScreen, float HeightOnScreen,
            // variable below states which image we want to extract from text file data
            int ImageIndexWithinTextureMap);
        void PushTexturedShape16(
            // 3 variables below set sprite position and size on screen, height is calculated proportionally based on width and original image within texture
            float ShapeXonScreen, float ShapeYonScreen, float WidthOnScreen,
            // variable below states which image we want to extract from text file data
            int ImageIndexWithinTextureMap);
        void ReadTextureMapInfoFromFile(const Tilc::TExtString& FilePath);
        void PrintVertexBuffer();
        void PrintVertexBuffer16();
        void SetStandard2DRenderConfig(const Tilc::TExtString& TextureMapInfoFilePath, const Tilc::TExtString& ResTextureId);
        void ClearData()
        {
            m_VertexData.clear();
            m_IndexData.clear();
            m_VertexData16.clear();
            m_IndexData8.clear();
        }
	protected:
		int GetIndexOfVertexComponent(EVertexComponent SearchType = EVertexComponent::EVC_Position);
		int GetLocationOfVertexComponent(EVertexComponent SearchType = EVertexComponent::EVC_Position);
		int GetStrideElemsCount();

	private:
		size_t m_IndexCount;
		size_t m_IndexCount8;
        std::vector<SDL_Rect> m_ImagesWithinTextureMapDescriptions;
        int TextureMapWidth;
        int TextureMapHeight;
	};

	template <typename T, typename U>
	void TMesh::CreateVAOAndBuffers(int VertexCount)
	{
		m_IndexCount = 0;
		m_IndexCount8 = 0;
		int ItemsComponentsCount = m_VertexComponents.size();
		int StrideElemsCount = GetStrideElemsCount();
		m_VertexCount = VertexCount;

#if FORCE_OPENGL_ES == 1
        // Create VAO
        glGenVertexArrays(1, &m_VAO);
        glBindVertexArray(m_VAO);

        // Create VBO
        glGenBuffers(1, &m_VBO);
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

        if (sizeof(T) == 2)
        {
            glBufferData(GL_ARRAY_BUFFER, VertexCount * StrideElemsCount * sizeof(Tilc::float16), m_VertexData16.data(), GL_STATIC_DRAW);
        }
        else
        {
            glBufferData(GL_ARRAY_BUFFER, VertexCount * StrideElemsCount * sizeof(GLfloat), m_VertexData.data(), GL_STATIC_DRAW);
        }

        // Create EBO
        if (m_IndexData8.size() > 0 || m_IndexData.size() > 0)
        {
            glGenBuffers(1, &m_EBO);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);

            if (sizeof(U) == 1)
            {
                glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_IndexData8.size() * sizeof(GLubyte), m_IndexData8.data(), GL_STATIC_DRAW);
                m_IndexCount8 = m_IndexData8.size();
            }
            else
            {
                glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_IndexData.size() * sizeof(GLuint), m_IndexData.data(), GL_STATIC_DRAW);
                m_IndexCount = m_IndexData.size();
            }
        }

        // Enable vertex attributes
        for (int i = 0; i < m_VertexComponents.size(); ++i)
        {
            const auto& vc = m_VertexComponents[i];

            if (vc.m_Location != -1)
            {
                glEnableVertexAttribArray(vc.m_Location);

                GLsizei stride = (sizeof(T) == 2) ? StrideElemsCount * sizeof(Tilc::float16) : StrideElemsCount * sizeof(GLfloat);

                const GLvoid* offset = (sizeof(T) == 2) ? (const GLvoid*)(vc.m_StartIndexInStride * sizeof(Tilc::float16)) : (const GLvoid*)(vc.m_StartIndexInStride * sizeof(GLfloat));

                GLenum type = (sizeof(T) == 2) ? GL_HALF_FLOAT : GL_FLOAT;

                glVertexAttribPointer(vc.m_Location, vc.m_ElemsCount, type, GL_FALSE, stride, offset);
            }
        }

        // Bind textures
        for (int i = 0; i < m_Textures.size(); ++i)
        {
            glActiveTexture(GL_TEXTURE0 + m_Textures[i].m_BindingUnit);
            glBindTexture(GL_TEXTURE_2D, m_Textures[i].m_Texture);
        }

        glBindVertexArray(0);
#else
		// Create VAO
		glCreateVertexArrays(1, &m_VAO);
		glBindVertexArray(m_VAO);

		// Create VBO
		glCreateBuffers(1, &m_VBO);
		if (sizeof(T) == 2)
		{
			glNamedBufferStorage(m_VBO, VertexCount * StrideElemsCount * sizeof(Tilc::float16), m_VertexData16.data(), 0);
		}
		else
		{
			glNamedBufferStorage(m_VBO, VertexCount * StrideElemsCount * sizeof(GLfloat), m_VertexData.data(), 0);
		}

		// Create EBO
		if (m_IndexData8.size() > 0 || m_IndexData.size() > 0)
		{
			glCreateBuffers(1, &m_EBO);
			if (sizeof(U) == 1)
			{
				glNamedBufferStorage(m_EBO, m_IndexData8.size() * sizeof(GLubyte), m_IndexData8.data(), 0);
				m_IndexCount8 = m_IndexData8.size();
			}
			else
			{
				glNamedBufferStorage(m_EBO, m_IndexData.size() * sizeof(GLuint), m_IndexData.data(), 0);
				m_IndexCount = m_IndexData.size();
			}

			// Attach Index Buffer (Element Buffer)
			glVertexArrayElementBuffer(m_VAO, m_EBO);
		}

		// Enable vertex attributes
		for (int i = 0; i < m_VertexComponents.size(); ++i)
		{
			if (m_VertexComponents[i].m_Location != -1)
			{
				glEnableVertexArrayAttrib(m_VAO, m_VertexComponents[i].m_Location);
				if (sizeof(T) == 2)
				{
					glVertexArrayAttribFormat(m_VAO, m_VertexComponents[i].m_Location, m_VertexComponents[i].m_ElemsCount, GL_HALF_FLOAT, GL_FALSE, 0);
					glVertexArrayVertexBuffer(m_VAO, m_VertexComponents[i].m_Location, m_VBO, m_VertexComponents[i].m_StartIndexInStride * sizeof(Tilc::float16), StrideElemsCount * sizeof(Tilc::float16));
				}
				else
				{
					glVertexArrayAttribFormat(m_VAO, m_VertexComponents[i].m_Location, m_VertexComponents[i].m_ElemsCount, GL_FLOAT, GL_FALSE, 0);
					glVertexArrayVertexBuffer(m_VAO, m_VertexComponents[i].m_Location, m_VBO, m_VertexComponents[i].m_StartIndexInStride * sizeof(GLfloat), StrideElemsCount * sizeof(GLfloat));
				}
				glVertexArrayAttribBinding(m_VAO, m_VertexComponents[i].m_Location, m_VertexComponents[i].m_Location);
			}
		}

		// Bind textures
		for (int i = 0; i < m_Textures.size(); ++i)
		{
			glBindTextureUnit(m_Textures[i].m_BindingUnit, m_Textures[i].m_Texture);
		}
		glBindVertexArray(0);
#endif

		m_VertexData16.clear();
		m_VertexData.clear();
		m_IndexData8.clear();
		m_IndexData.clear();
	}

}
