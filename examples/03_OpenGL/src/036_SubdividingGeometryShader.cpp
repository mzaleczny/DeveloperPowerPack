#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string>
#include <iostream>
#include <vector>
#include <print>
#include <filesystem>
#include "Tilc/Tilc.h"
#include "Tilc/Utils/Matrix.h"
#include "Tilc/Game.h"
#include "Tilc/Game3D/Camera.h"
#include "Tilc/Game3D/Mesh.h"
#include "Tilc/Game3D/OpenGL/OpenGLUtils.h"
#include "Tilc/Game3D/TextRenderer.h"

constexpr const int SCR_WIDTH = 1280;
constexpr const int SCR_HEIGHT = 960;
int sub_divisions = 1;
int ButtonPressed = 0, oldX=0, oldY=0;
float rX=25, rY=-40, dist = -35;
Tilc::TMatrix4<float> P(true);
Tilc::TMatrix4<float> MV(true);
Tilc::TVector3D<float> CameraPos;
Tilc::TVector3D<float> CameraRight;
Tilc::TVector3D<float> CameraUp;
Tilc::TVector3D<float> CameraTarget;
float AlphaX = 0.0f;
float AlphaY = 0.0f;
constexpr float RotationSensitivity = 0.005f;
Tilc::Game3D::TCamera* Cam{};
Tilc::Game3D::TTextRenderer* TextContent{};

class TStaticMesh : public Tilc::Game3D::TMesh
{
public:
	TStaticMesh(Tilc::Game3D::OpenGL::TPipeline* Pipeline);
};
TStaticMesh* Mesh{};
Tilc::Game3D::OpenGL::TPipeline* Pipeline{};

void Reset()
{
	oldY = 0;
	oldX = 0;
	CameraPos = {0.0f, 35.0f, 35.0f};
	CameraRight = {1.0f, 0.0f, 0.0f};
	CameraUp = {0.0f, 1.0f, 0.0f};
	CameraTarget = {0.0f, 0.0f, 0.0f};
	Cam->m_Position = CameraPos;
	Cam->LookAt(CameraTarget);
	AlphaX = 0.0f;
	AlphaY = 0.0f;
	sub_divisions = 1;
}

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[])
{
	std::string WindowTitle("OpenGL Simple Triangle");
	SDL_SetAppMetadata(WindowTitle.c_str(), "1.0", "cc.progmar.zageszczajacy-shader-geometrii");

	Tilc::GameObject = new Tilc::TGame(Tilc::EGameType::Game3D);
	SDL_AppResult Result = Tilc::InitTilc(WindowTitle, SCR_WIDTH, SCR_HEIGHT, 0, true);
	if (Result != SDL_APP_CONTINUE)
	{
		return Result;
	}
	//SDL_Log("Current Directory: %s\n", std::filesystem::current_path().string().c_str());


	// Load OpenGL entry points using glad. Must be here alse because dll have its own pointers to gl functions that are not visible to exe file
	gladLoadGL();
	Tilc::Game3D::OpenGL::PrintGLVersionInfo();

	//Get vertex attribute location
	Pipeline = new Tilc::Game3D::OpenGL::TPipeline(
R"(
#version 460 core
#extension GL_ARB_separate_shader_objects: enable

layout (location = 0) in vec3 VertexPos;

out gl_PerVertex
{
    vec4 gl_Position;
    float gl_PointSize;
    float gl_ClipDistance[];
};

void main()
{
	gl_Position = vec4(VertexPos, 1);
}
)",
		R"(
#version 460 core

out vec4 FragColor;

void main()
{
	FragColor = vec4(1,1,1,1);
}
)",

		R"(
#version 460 core

layout (triangles) in;
layout (triangle_strip, max_vertices=256) out;

in gl_PerVertex
{
    vec4 gl_Position;
} gl_in[];

out gl_PerVertex
{
    vec4 gl_Position;
};

uniform int sub_divisions;
uniform mat4 MVP;

void main()
{
	vec4 v0 = gl_in[0].gl_Position;
	vec4 v1 = gl_in[1].gl_Position;
	vec4 v2 = gl_in[2].gl_Position;


	float dx = abs(v0.x - v2.x) / sub_divisions;
	float dz = abs(v0.z - v1.z) / sub_divisions;
	float x = v0.x;
	float z = v0.z;
	for(int j=0; j < sub_divisions * sub_divisions; ++j)
	{
		gl_Position = MVP * vec4(x,0,z,1);
		EmitVertex();

		gl_Position = MVP * vec4(x,0,z+dz,1);
		EmitVertex();

		gl_Position = MVP * vec4(x+dx,0,z,1);
		EmitVertex();

		gl_Position = MVP * vec4(x+dx,0,z+dz,1);
		EmitVertex();

		EndPrimitive();

		x += dx;
		if((j+1) % sub_divisions == 0)
		{
			x = v0.x;
			z += dz;
		}
	}
}
)"
	);
	if (!Pipeline)
	{
		SDL_Log("Error: Unable to create Pipeline\n");
		return SDL_APP_FAILURE;
	}
	Pipeline->AddUniforms(Pipeline->m_GeometryShader, {"MVP", "sub_divisions"});
	P = Tilc::Ortho(1,-1,1,-1,1,0.1f,100.0f);

	Mesh = new TStaticMesh(Pipeline);
	if (!Mesh)
	{
		SDL_Log("Error: Unable to create Mesh\n");
		return SDL_APP_FAILURE;
	}

	Tilc::GameObject->AddCamera(CameraPos, CameraRight, CameraUp);
	Cam = Tilc::GameObject->GetCurrentCamera();
	Cam->LookAt(CameraTarget);

	// Dla Mesha Tekstowego tekstura i obiekty na nim sa generowane dynamicznie wiec do ponizszej funkcji przekazujemy puste parametr, zeby
	// tekstura nie byla w niej ustawiana
	TextContent = new Tilc::Game3D::TTextRenderer();
	if (!TextContent)
	{
		SDL_Log("Couldn't create Text Content Mesh");
		return SDL_APP_FAILURE;
	}
	Tilc::GameObject->AddFont("MainFont", "assets/fonts/arial.ttf", 20);
	TextContent->SetStandard2DRenderConfig("", "");
	// Push BG Image
	TextContent->PushTextForRender16(-1.0f, 1.0f, "Press \"0\" to restore defaults", "MainFont", { 0xff, 0xff, 0xff, 0xff });
	TextContent->PushTextForRender16(-1.0f, 0.93f, "Press Arrow \"Left / Right\" to decrease / increase sub_divisions (min:1 max 8)", "MainFont", { 0xff, 0xff, 0xff, 0xff });
	TextContent->UpdateVertexArraysAndVAO(true);

	P = Tilc::Perspective(45.0f, static_cast<float>(SCR_WIDTH) / SCR_HEIGHT, 0.1f, 1000.f);
	Reset();

	return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
{
	if (event->type == SDL_EVENT_QUIT)
	{
		return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
	}
	//Toggle quad
	else if (event->type == SDL_EVENT_KEY_DOWN)
	{
		switch (event->key.key)
		{
		case SDLK_0:
			Reset();
			break;
		case SDLK_RIGHT:
			// poniższa róœnanie musi być spełnione, bo jeśli nie to liczba wgenerowanych wirzchołków jest większa od 256 i shader geometrii
			// obetnie nadmiarowe wierzchołki co spowoduje nieprawidłowo wygenerowanym meshem
			if (4 * (sub_divisions+1) * (sub_divisions+1) <= 256)
			{
				++sub_divisions;
				std::print("sub_divisions: {}\n", sub_divisions);
			}
			break;
		case SDLK_LEFT:
			if (sub_divisions > 1)
			{
				--sub_divisions;
				std::print("sub_divisions: {}\n", sub_divisions);
			}
			break;
		}
	}
	else if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN)
	{
		switch (event->button.button)
		{
		case SDL_BUTTON_LEFT:
			ButtonPressed = 1;
			break;
		case SDL_BUTTON_MIDDLE:
			ButtonPressed = 2;
			oldX = event->button.x;
			oldY = event->button.y;
			break;
		}
	}
	else if (event->type == SDL_EVENT_MOUSE_BUTTON_UP)
	{
		ButtonPressed = 0;
	}
	else if (event->type == SDL_EVENT_MOUSE_MOTION && ButtonPressed)
	{
		if (ButtonPressed == 2)
		{
			Cam->m_Position.z += (event->button.y - oldY)/60.0f;
			CameraTarget.z += (event->button.y - oldY)/60.0f;
			Cam->m_Position.x += (event->button.x - oldX)/60.0f;
			CameraTarget.x += (event->button.x - oldX)/60.0f;
			Cam->LookAt(CameraTarget);
		}
		else if (ButtonPressed == 1)
		{
			// Ruch w poziomie (X) obraca wokół osi Y, ruch w pionie (Y) wokół osi X
			AlphaY += event->motion.xrel * RotationSensitivity;
			AlphaX += event->motion.yrel * RotationSensitivity;
		}
		oldX = event->button.x;
		oldY = event->button.y;
	}

	return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void* appstate)
{
	static SDL_Window* window = Tilc::GameObject->GetContext()->m_Window->GetRenderWindow();

	glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
	//Clear color buffer
	glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	Tilc::TMatrix4<GLfloat> Model(true);
	Model = Tilc::RotateAroundYAxis(Model, -AlphaY);
	Model = Tilc::RotateAroundXAxis(Model, -AlphaX);
	Cam = Tilc::GameObject->GetCurrentCamera();

	for (int z = 0; z < 2; ++z)
	{
		for (int x = 0; x < 2; ++x)
		{
			Tilc::TMatrix4<GLfloat> Translated(true);
			Translated = Tilc::Translate(Model, {static_cast<float>(x * 10) - 5.0f, 0, static_cast<float>(z * 10)});
			Tilc::TMatrix4<GLfloat> MVP = P * Cam->m_ViewMatrix * Translated;
			Mesh->SetWireframe(true);
			Mesh->m_Pipeline->Bind();
			Mesh->m_Pipeline->SetMat4(Mesh->m_Pipeline->m_GeometryShader, "MVP", MVP.Elems);
			Mesh->m_Pipeline->SetInt(Mesh->m_Pipeline->m_GeometryShader, "sub_divisions", sub_divisions);
			Mesh->Render(GL_TRIANGLES);
		}
	}

	//Unbind program
	Pipeline->Unbind();

	TextContent->Render(GL_TRIANGLES, true);

	SDL_GL_SwapWindow(window);

	return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void* appstate, SDL_AppResult result)
{
	/* SDL will clean up the window/renderer for us. */
	if (Mesh)
	{
		delete Mesh;
		Mesh = nullptr;
	}

	if (Pipeline)
	{
		delete Pipeline;
		Pipeline = nullptr;
	}

	if (TextContent)
	{
		delete TextContent;
		TextContent = nullptr;
	}

	SDL_Log("App Quit: Application was being running by %lu seconds", SDL_GetTicks() / 1000);
}




TStaticMesh::TStaticMesh(Tilc::Game3D::OpenGL::TPipeline* Pipeline)
	: Tilc::Game3D::TMesh(Pipeline)
{
	using VertexType = Tilc::Game3D::TVertexPos;
	m_VertexCount = 4;
	m_VertexData.ResizeForElems<VertexType>(m_VertexCount);
	auto* v = &m_VertexData.VertexAt<VertexType>(0);
	v[0].m_Position = {-5,0,-5};
	v[1].m_Position = {-5,0,5};
	v[2].m_Position = {5,0,5};
	v[3].m_Position = {5,0,-5};

	m_IndexData.assign({ 0, 1, 2, 0, 2, 3 });
	m_VertexComponents.push_back({ Tilc::Game3D::EVertexComponent::EVC_Position, 3, glGetAttribLocation(Pipeline->m_VertexShader, "VertexPos"), 0 });
	SetStrideElemsCount(3);
	CreateVAOAndBuffers<float, GLuint>(4);
}
