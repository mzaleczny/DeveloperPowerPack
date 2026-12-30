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
#include "Tilc/Game3D/Resources/TextureManager.h"
#include "Tilc/Game3D/TextRenderer.h"
#include "Tilc/Audio/Music.h"

constexpr const int SCR_WIDTH = 1200;
constexpr const int SCR_HEIGHT = 900;

constexpr const int NUM_X = 100;
constexpr const int NUM_Z = 100;
constexpr const float SIZE_X = 3;
constexpr const float SIZE_Z = 3;
constexpr const float HALF_SIZE_X = SIZE_X/2.0f;
constexpr const float HALF_SIZE_Z = SIZE_Z/2.0f;

//szybkość fali
const float SPEED = 3;
//macierze rzutowania oraz modelu i widoku
Tilc::TMatrix4<float>  P(true);
int ButtonPressed = 0;
float distZ = 1.0f;
float distX = 1.0f;
float distY = 1.0f;
float oldY = 0;
float oldX = 0;
Tilc::TVector3D<float> CameraPos{0.0f, 2.0f, 4.0f};
Tilc::TVector3D<float> CameraRight{1.0f, 0.0f, 0.0f};
Tilc::TVector3D<float> CameraUp{0.0f, 1.0f, 0.0f};
Tilc::TVector3D<float> CameraTarget{0.0f, 0.0f, 0.0f};
float AlphaX = 0.0f;
float AlphaY = 0.0f;
bool FillWithColor = false;
bool DrawOutline = true;
bool DrawBackground = true;
constexpr float RotationSensitivity = 0.005f;
Tilc::Game3D::TCamera* Cam{};
float amplitude = 0.0325f;
float frequency = 4.0f;

class TStaticMesh : public Tilc::Game3D::TMesh
{
public:
	TStaticMesh(Tilc::Game3D::OpenGL::TPipeline* Pipeline);
};
TStaticMesh* Mesh{};


class TStaticMeshOutline : public Tilc::Game3D::TMesh
{
public:
	TStaticMeshOutline(Tilc::Game3D::OpenGL::TPipeline* Pipeline);
};
TStaticMeshOutline* MeshOutline{};

class TStaticMeshIslandBg : public Tilc::Game3D::TMesh
{
public:
	TStaticMeshIslandBg(Tilc::Game3D::OpenGL::TPipeline* Pipeline);
};
TStaticMeshIslandBg* MeshIslandBg{};


Tilc::Game3D::OpenGL::TPipeline* Pipeline{};
Tilc::Game3D::OpenGL::TPipeline* PipelineWithCull{};
Tilc::Game3D::OpenGL::TPipeline* PipelineIslandBg{};
Tilc::Game3D::TTextRenderer* TextContent{};
Tilc::Audio::TMusic* Music{};

void Reset()
{
	distZ = 1.0f;
	distX = 1.0f;
	distY = 1.0f;
	oldY = 0;
	oldX = 0;
	CameraPos = {0.0f, 2.0f, 4.0f};
	CameraRight = {1.0f, 0.0f, 0.0f};
	CameraUp = {0.0f, 1.0f, 0.0f};
	CameraTarget = {0.0f, 0.0f, 0.0f};
	Cam->m_Position = CameraPos;
	Cam->LookAt(CameraTarget);
	AlphaX = 0.0f;
	AlphaY = 0.0f;
	amplitude = 0.0325f;
	frequency = 4.0f;
}

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[])
{
	std::string WindowTitle("OpenGL Making Wave");
	SDL_SetAppMetadata(WindowTitle.c_str(), "1.0", "cc.progmar.making-wave");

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

// smooth - gładka interpolacja - domyślny kwalifikator, gdy go nie podano
smooth out vec4 vColor;
// flat - zostanie ustawiony dla wszystkich wierzchołków kolor ostatniego wierzchołka
//flat out vec4 vColor;

out gl_PerVertex
{
    vec4 gl_Position;
    float gl_PointSize;
    float gl_ClipDistance[];
};

uniform mat4 MVP;
uniform float time;
uniform vec3 LineColor;
uniform float amplitude;
uniform float frequency;
const float PI = 3.14159;
const vec3 LightCyan = vec3(0.55, 0.90, 1.00); // jasny błękit / cyjan
const vec3 LightSky  = vec3(0.30, 0.68, 1.00); // jasny niebieski

void main()
{
	float distance = length(VertexPos);
	float s = sin(-PI * distance * frequency + time);
	float y = amplitude * s;
	gl_Position = MVP * vec4(VertexPos.x, y, VertexPos.z + 0.15f, 1);
	//gl_Position = MVP * vec4(VertexPos, 1);
	if (LineColor.x > 0.0f || LineColor.y > 0.0f || LineColor.z > 0.0f)
	{
		vColor = vec4(LineColor, 1);
	}
	else
	{
		float t = clamp(s * 0.5 + 0.5, 0.0, 1.0);
		vColor = vec4(mix(LightSky, LightCyan, t), 1.0f);
	}
}
)",
		R"(
#version 460 core

out vec4 FragColor;
smooth in vec4 vColor;
//flat in vec4 vColor;

void main()
{
	FragColor = vColor;
}
)",

		""
	);
	if (!Pipeline)
	{
		SDL_Log("Error: Unable to create Pipeline\n");
		return SDL_APP_FAILURE;
	}
	Pipeline->AddUniforms(Pipeline->m_VertexShader, {"MVP", "time", "LineColor", "amplitude", "frequency"});


	PipelineWithCull = new Tilc::Game3D::OpenGL::TPipeline(
R"(
#version 460 core
#extension GL_ARB_separate_shader_objects: enable

layout (location = 0) in vec3 VertexPos;

// smooth - gładka interpolacja - domyślny kwalifikator, gdy go nie podano
smooth out vec4 vColor;
// flat - zostanie ustawiony dla wszystkich wierzchołków kolor ostatniego wierzchołka
//flat out vec4 vColor;

out gl_PerVertex
{
    vec4 gl_Position;
    float gl_PointSize;
    float gl_ClipDistance[];
};

uniform mat4 MVP;
uniform float time;
uniform vec3 LineColor;
uniform float amplitude;
uniform float frequency;
const float PI = 3.14159;
const vec4 Blue = vec4(0.0f, 0.0f, 1.0f, 1.0f);

void main()
{
	float distance = length(VertexPos);
	float s = sin(-PI * distance * frequency + time);
	float y = amplitude * s;
	gl_Position = MVP * vec4(VertexPos.x, y, VertexPos.z + 0.15f, 1);
	//gl_Position = MVP * vec4(VertexPos, 1);
	if (LineColor.x > 0.0f || LineColor.y > 0.0f || LineColor.z > 0.0f)
	{
		vColor = vec4(LineColor, 1);
	}
	else
	{
		vColor = Blue;
		vColor.b = clamp(s * vColor.b, 0.333f, 1.0f);
	}
}
)",
		R"(
#version 460 core

out vec4 FragColor;
smooth in vec4 vColor;
//flat in vec4 vColor;

void main()
{
	FragColor = vColor;
}
)",

		R"(
#version 460 core
#extension GL_ARB_separate_shader_objects: enable

layout(lines) in;
layout(line_strip, max_vertices = 2) out;

in gl_PerVertex
{
    vec4 gl_Position;
} gl_in[];

out gl_PerVertex
{
    vec4 gl_Position;
};

in vec4 vColor[];
out vec4 gColor;

bool insideFrustum(vec4 p)
{
    return p.w > 0.0 &&
           abs(p.x) <= p.w &&
           abs(p.y) <= p.w &&
           abs(p.z) <= p.w;
}

void main()
{
    vec4 p0 = gl_in[0].gl_Position;
    vec4 p1 = gl_in[1].gl_Position;

    if (!insideFrustum(p0) || !insideFrustum(p1))
    {
        return; // ubijamy cały odcinek, jeśli choć jeden koniec jest poza bryłą widoku
    }

    gl_Position = p0;
    gColor = vColor[0];
    EmitVertex();

    gl_Position = p1;
    gColor = vColor[1];
    EmitVertex();

    EndPrimitive();
}
)"
	);
	Tilc::Game3D::OpenGL::PrintOpenGLError("after new: ");
	if (!PipelineWithCull)
	{
		SDL_Log("Error: Unable to create PipelineWithCull\n");
		return SDL_APP_FAILURE;
	}
	PipelineWithCull->AddUniforms(PipelineWithCull->m_VertexShader, {"MVP", "time", "LineColor", "amplitude", "frequency"});


	PipelineIslandBg = new Tilc::Game3D::OpenGL::TPipeline(
R"(
#version 460 core
#extension GL_ARB_separate_shader_objects: enable

layout (location = 0) in vec3 VertexPos;
layout (location = 1) in vec2 VertexTexCoord;

out gl_PerVertex
{
    vec4 gl_Position;
    float gl_PointSize;
    float gl_ClipDistance[];
};

out vec2 texCoord;

void main()
{
	gl_Position = vec4(VertexPos, 1.0f);
	texCoord = VertexTexCoord;
}
)",
		R"(
#version 460 core
layout (binding=0) uniform sampler2D texture;

in vec2 texCoord;
out vec4 FragColor;

void main()
{
	vec2 uv1 = texCoord.xy;
	FragColor = texture2D(texture, uv1);
}
)",

		""
	);
	Tilc::Game3D::OpenGL::PrintOpenGLError("after new: ");
	if (!PipelineWithCull)
	{
		SDL_Log("Error: Unable to create PipelineWithCull\n");
		return SDL_APP_FAILURE;
	}
	PipelineWithCull->AddUniforms(PipelineWithCull->m_VertexShader, {"MVP", "time", "LineColor", "amplitude", "frequency"});

	//P = Tilc::Ortho(1,-1,1,-1,1,0.1f,100.0f);
	P = Tilc::Perspective(45.0f, static_cast<float>(SCR_WIDTH) / SCR_HEIGHT, 0.1f, 1000.f);

	Mesh = new TStaticMesh(Pipeline);
	if (!Mesh)
	{
		SDL_Log("Error: Unable to create Mesh\n");
		return SDL_APP_FAILURE;
	}

	MeshOutline = new TStaticMeshOutline(Pipeline);
	if (!MeshOutline)
	{
		SDL_Log("Error: Unable to create MeshOutline\n");
		return SDL_APP_FAILURE;
	}

	MeshIslandBg = new TStaticMeshIslandBg(PipelineIslandBg);
	if (!MeshIslandBg)
	{
		SDL_Log("Error: Unable to create MeshIslandBg\n");
		return SDL_APP_FAILURE;
	}

	Tilc::GameObject->AddCamera(CameraPos, CameraRight, CameraUp);
	Cam = Tilc::GameObject->GetCurrentCamera();
	Cam->LookAt(CameraTarget);

	TextContent = new Tilc::Game3D::TTextRenderer();
	if (!TextContent)
	{
		SDL_Log("Couldn't create Text Content Mesh");
		return SDL_APP_FAILURE;
	}

	// Dla Mesha Tekstowego tekstura i obiekty na nim sa generowane dynamicznie wiec do ponizszej funkcji przekazujemy puste parametr, zeby
	// tekstura nie byla w niej ustawiana
	Tilc::GameObject->AddFont("MainFont", "assets/fonts/arial.ttf", 20);
	TextContent->SetStandard2DRenderConfig("", "");
	// Push BG Image
	TextContent->PushTextForRender16(-1.0f, 1.0f, "Press \"O\" to draw lake outline", "MainFont", { 0x33, 0x33, 0x33, 255 });
	TextContent->PushTextForRender16(-1.0f, 0.93f, "Press \"F\" to fill lake", "MainFont", { 0x33, 0x33, 0x33, 255 });
	TextContent->PushTextForRender16(-1.0f, 0.86f, "Press \"B\" to draw background", "MainFont", { 0x33, 0x33, 0x33, 255 });
	TextContent->PushTextForRender16(-1.0f, 0.79f, "Press \"LMB+Drag\" to rotate lake", "MainFont", { 0x33, 0x33, 0x33, 255 });
	TextContent->PushTextForRender16(-1.0f, 0.72f, "Press \"MMB+Drag\" to move forward/backward and left/right", "MainFont", { 0x33, 0x33, 0x33, 255 });
	TextContent->PushTextForRender16(-1.0f, 0.65f, "Press \"PAGE_UP / PAGE_DOWN\" to increase/decrease wave amplitude", "MainFont", { 0x33, 0x33, 0x33, 255 });
	TextContent->UpdateVertexArraysAndVAO(true);

	Music = new Tilc::Audio::TMusic(Tilc::GameObject->GetContext()->m_MixMixer, "./assets/sfx/Goblin Loop.ogg", true);
	if (Music)
	{
		Music->Play(35.0f, -1);
	}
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
		case SDLK_B:
			DrawBackground = !DrawBackground;
			if (DrawBackground)
			{
				Music->Play(35.0f, -1);
			}
			else
			{
				Music->Stop(0);
			}
			break;
		case SDLK_F:
			FillWithColor = !FillWithColor;
			break;
		case SDLK_O:
			DrawOutline = !DrawOutline;
			break;
		case SDLK_R:
			Mesh->m_DoRender = !Mesh->m_DoRender;
			break;
		case SDLK_1:
			Mesh->SetPipeline(Pipeline);
			MeshOutline->SetPipeline(Pipeline);
			break;
		case SDLK_2:
			Mesh->SetPipeline(PipelineWithCull);
			MeshOutline->SetPipeline(PipelineWithCull);
			break;
		case SDLK_0:
			Reset();
			break;
		case SDLK_PAGEUP:
			amplitude += 0.005f;
			break;
		case SDLK_PAGEDOWN:
			amplitude -= 0.005f;
			break;
		case SDLK_RIGHT:
			frequency += 0.01f;
			break;
		case SDLK_LEFT:
			frequency -= 0.01f;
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

	Tilc::GameObject->Update();

	glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
	//Clear color buffer
	glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	Tilc::TMatrix4<GLfloat> Model(true);
	Model = Tilc::RotateAroundYAxis(Model, -AlphaY);
	Model = Tilc::RotateAroundXAxis(Model, -AlphaX);
	Cam = Tilc::GameObject->GetCurrentCamera();
	Tilc::TMatrix4<GLfloat> MVP = P * Cam->m_ViewMatrix * Model;

	if (FillWithColor)
	{
		Mesh->m_Pipeline->Bind();
		Mesh->m_Pipeline->SetMat4(Mesh->m_Pipeline->m_VertexShader, "MVP", MVP.Elems, true);
		Mesh->m_Pipeline->SetFloat(Mesh->m_Pipeline->m_VertexShader, "time", Tilc::GameObject->m_TotalElapsed / 1000000000.0f);
		Mesh->m_Pipeline->SetFloat(Mesh->m_Pipeline->m_VertexShader, "amplitude", amplitude);
		Mesh->m_Pipeline->SetFloat(Mesh->m_Pipeline->m_VertexShader, "frequency", frequency);
		Mesh->m_Pipeline->SetVec3(Mesh->m_Pipeline->m_VertexShader, "LineColor", 0.0f, 0.0f, 0.0f);
		Mesh->Render(GL_TRIANGLES);
		Mesh->m_Pipeline->Unbind();
	}

	if (DrawOutline)
	{
		MeshOutline->m_Pipeline->Bind();
		MeshOutline->m_Pipeline->SetMat4(MeshOutline->m_Pipeline->m_VertexShader, "MVP", MVP.Elems, true);
		MeshOutline->m_Pipeline->SetFloat(MeshOutline->m_Pipeline->m_VertexShader, "time", Tilc::GameObject->m_TotalElapsed / 1000000000.0f);
		Mesh->m_Pipeline->SetFloat(Mesh->m_Pipeline->m_VertexShader, "amplitude", amplitude);
		Mesh->m_Pipeline->SetFloat(Mesh->m_Pipeline->m_VertexShader, "frequency", frequency);
		MeshOutline->m_Pipeline->SetVec3(MeshOutline->m_Pipeline->m_VertexShader, "LineColor", 1.0f, 1.0f, 1.0f);
		MeshOutline->Render(GL_LINES);
		MeshOutline->m_Pipeline->Unbind();
	}

	if (DrawBackground)
	{
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		MeshIslandBg->m_Pipeline->Bind();
		MeshIslandBg->Render(GL_TRIANGLES);
		MeshIslandBg->m_Pipeline->Unbind();
		glDisable(GL_BLEND);
	}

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

	if (MeshOutline)
	{
		delete MeshOutline;
		MeshOutline = nullptr;
	}

	if (MeshOutline)
	{
		delete MeshOutline;
		MeshOutline = nullptr;
	}

	if (MeshIslandBg)
	{
		delete MeshIslandBg;
		MeshIslandBg = nullptr;
	}

	if (Pipeline)
	{
		delete Pipeline;
		Pipeline = nullptr;
	}

	if (PipelineWithCull)
	{
		delete PipelineWithCull;
		PipelineWithCull = nullptr;
	}

	if (PipelineIslandBg)
	{
		delete PipelineIslandBg;
		PipelineIslandBg = nullptr;
	}

	if (TextContent)
	{
		delete TextContent;
		TextContent = nullptr;
	}

	if (Music)
	{
		delete Music;
		Music = nullptr;
	}

	SDL_Log("App Quit: Application was being running by %lu seconds", SDL_GetTicks() / 1000);
}




TStaticMesh::TStaticMesh(Tilc::Game3D::OpenGL::TPipeline* Pipeline)
	: Tilc::Game3D::TMesh(Pipeline)
{
	using VertexType = Tilc::Game3D::TVertexPos;

	// Liczba quadów (prostokątnych komórek) na siatce: (NUM_X-1)*(NUM_Z-1)
	// Liczba trójkątów składających się na te quady (prostokątnych komórek) na siatce: 2*(NUM_X-1)*(NUM_Z-1)
	// Liczba indeksów dla trybu rysowania GL_TRIANGLES dla trójkątów składających się na te quady (prostokątnych komórek) na siatce: 3*2*(NUM_X-1)*(NUM_Z-1)

	/*******************************************************************************************************************
	// KWADRAT
	int VertexCount = NUM_X * NUM_Z;
	m_VertexData.ResizeForElems<VertexType>(VertexCount);
	Tilc::Game3D::TVertexPos* v = &m_VertexData.VertexAt<VertexType>(0);
	int count = 0;
	for (int z = 0; z < NUM_Z; ++z)
	{
		for (int x = 0; x < NUM_X; ++x)
		{
			v[count].m_Position = {
				((static_cast<float>(x)/static_cast<float>(NUM_X-1)) * 2 - 1) * HALF_SIZE_X,
				0.0f,
				((static_cast<float>(z)/static_cast<float>(NUM_Z-1)) * 2 - 1) * HALF_SIZE_Z,
			};
			//std::println("{}:  ({}, {}): ({}, {}, {})", count, x, z, v[count].m_Position.x, v[count].m_Position.y, v[count].m_Position.z);
			++count;
		}
	}

	int ind = 0;
	m_IndexData.resize((NUM_X-1)*(NUM_Z-1)*2*3);
	GLuint* id = m_IndexData.data();
	for (int z = 0; z < NUM_Z - 1; ++z)
	{
		for (int x = 0; x < NUM_X - 1; ++x)
		{
			unsigned int topLeft     = z * NUM_X + x;
			unsigned int topRight    = topLeft + 1;
			unsigned int bottomLeft  = (z + 1) * NUM_X + x;
			unsigned int bottomRight = bottomLeft + 1;

			// Pierwszy trójkąt
			*id++ = topLeft;
			*id++ = bottomLeft;
			*id++ = topRight;

			// Drugi trójkąt
			*id++ = topRight;
			*id++ = bottomLeft;
			*id++ = bottomRight;
		}
	}
	*******************************************************************************************************************/

	/*******************************************************************************************************************/
	// KOŁO
	/*******************************************************************************************************************/
	// Parametry okręgu (możesz też wynieść do constexpr)
	constexpr int RADIAL_SEGMENTS = 128; // liczba podziałów na obwodzie (jak NUM_X)
	constexpr int RING_SEGMENTS   = 40; // liczba pierścieni od środka do brzegu (jak NUM_Z)
	const float radius = std::min(HALF_SIZE_X, HALF_SIZE_Z);

	// Wierzchołki: środek (1) + RING_SEGMENTS * RADIAL_SEGMENTS na pierścieniach
	const int VertexCount = 1 + RING_SEGMENTS * RADIAL_SEGMENTS;
	m_VertexData.ResizeForElems<VertexType>(VertexCount);
	auto* v = &m_VertexData.VertexAt<VertexType>(0);

	// Wierzchołek 0: środek okręgu
	v[0].m_Position = { 0.0f, 0.0f, 0.0f };

	int count = 1;
	for (int r = 1; r <= RING_SEGMENTS; ++r)
	{
		const float t = static_cast<float>(r) / static_cast<float>(RING_SEGMENTS);
		const float currentRadius = t * radius;

		for (int s = 0; s < RADIAL_SEGMENTS; ++s)
		{
			const float angle = (static_cast<float>(s) / static_cast<float>(RADIAL_SEGMENTS)) * 2.0f * 3.14159265f;
			v[count].m_Position = {
				std::cos(angle) * currentRadius,
				0.0f,
				std::sin(angle) * currentRadius
			};
			++count;
		}
	}

	// Indeksy:
	// - pierwszy pierścień to wachlarz trójkątów wokół środka: RADIAL_SEGMENTS * 3
	// - kolejne (RING_SEGMENTS - 1) pierścieni to quady (2 trójkąty): (RING_SEGMENTS - 1) * RADIAL_SEGMENTS * 6
	m_IndexData.clear();
	m_IndexData.reserve(RADIAL_SEGMENTS * 3 + (RING_SEGMENTS - 1) * RADIAL_SEGMENTS * 6);

	// 1. Trójkąty łączące środek (0) z pierwszym pierścieniem
	for (int s = 0; s < RADIAL_SEGMENTS; ++s)
	{
		const unsigned int next = (s + 1) % RADIAL_SEGMENTS;
		const unsigned int currRing = 1 + s;
		const unsigned int nextRing = 1 + next;

		m_IndexData.push_back(0);
		m_IndexData.push_back(nextRing);
		m_IndexData.push_back(currRing);
	}

	// 2. Pasy trójkątów między kolejnymi pierścieniami
	for (int r = 1; r < RING_SEGMENTS; ++r)
	{
		const unsigned int ringStart     = 1 + (r - 1) * RADIAL_SEGMENTS;
		const unsigned int nextRingStart = 1 + r * RADIAL_SEGMENTS;

		for (int s = 0; s < RADIAL_SEGMENTS; ++s)
		{
			const unsigned int next = (s + 1) % RADIAL_SEGMENTS;

			const unsigned int i0 = ringStart + s;
			const unsigned int i1 = ringStart + next;
			const unsigned int i2 = nextRingStart + s;
			const unsigned int i3 = nextRingStart + next;

			// Pierwszy trójkąt
			m_IndexData.push_back(i0);
			m_IndexData.push_back(i1);
			m_IndexData.push_back(i3);

			// Drugi trójkąt
			m_IndexData.push_back(i0);
			m_IndexData.push_back(i3);
			m_IndexData.push_back(i2);
		}
	}

	m_VertexComponents.push_back({ Tilc::Game3D::EVertexComponent::EVC_Position, 3, glGetAttribLocation(Pipeline->m_VertexShader, "VertexPos"), offsetof(Tilc::Game3D::TVertexPosColor, m_Position) / sizeof(v->m_Position.x) });
	SetStrideElemsCount(3);
	CreateVAOAndBuffers<float, GLuint>(VertexCount);
}

TStaticMeshOutline::TStaticMeshOutline(Tilc::Game3D::OpenGL::TPipeline* Pipeline)
	: Tilc::Game3D::TMesh(Pipeline)
{
	using VertexType = Tilc::Game3D::TVertexPos;

	// Liczba quadów (prostokątnych komórek) na siatce: (NUM_X-1)*(NUM_Z-1)
	// Liczba trójkątów składających się na te quady (prostokątnych komórek) na siatce: 2*(NUM_X-1)*(NUM_Z-1)
	// Liczba indeksów dla trybu rysowania GL_TRIANGLES dla trójkątów składających się na te quady (prostokątnych komórek) na siatce: 3*2*(NUM_X-1)*(NUM_Z-1)

	/*******************************************************************************************************************
	// KWADRAT
	int VertexCount = NUM_X * NUM_Z;
	m_VertexData.ResizeForElems<VertexType>(VertexCount);
	Tilc::Game3D::TVertexPos* v = &m_VertexData.VertexAt<VertexType>(0);
	int count = 0;
	for (int z = 0; z < NUM_Z; ++z)
	{
		for (int x = 0; x < NUM_X; ++x)
		{
			v[count].m_Position = {
				((static_cast<float>(x)/static_cast<float>(NUM_X-1)) * 2 - 1) * HALF_SIZE_X,
				0.0f,
				((static_cast<float>(z)/static_cast<float>(NUM_Z-1)) * 2 - 1) * HALF_SIZE_Z,
			};
			//std::println("{}:  ({}, {}): ({}, {}, {})", count, x, z, v[count].m_Position.x, v[count].m_Position.y, v[count].m_Position.z);
			++count;
		}
	}

	int ind = 0;
	m_IndexData.resize((NUM_X-1)*(NUM_Z-1)*2*3);
	GLuint* id = m_IndexData.data();
	for (int z = 0; z < NUM_Z - 1; ++z)
	{
		for (int x = 0; x < NUM_X - 1; ++x)
		{
			unsigned int topLeft     = z * NUM_X + x;
			unsigned int topRight    = topLeft + 1;
			unsigned int bottomLeft  = (z + 1) * NUM_X + x;
			unsigned int bottomRight = bottomLeft + 1;

			// Pierwszy trójkąt
			*id++ = topLeft;
			*id++ = bottomLeft;
			*id++ = topRight;

			// Drugi trójkąt
			*id++ = topRight;
			*id++ = bottomLeft;
			*id++ = bottomRight;
		}
	}
	*******************************************************************************************************************/

	/*******************************************************************************************************************/
	// KOŁO
	/*******************************************************************************************************************/
// Parametry okręgu (możesz też wynieść do constexpr)
	constexpr int RADIAL_SEGMENTS = 128; // liczba podziałów na obwodzie (jak NUM_X)
	constexpr int RING_SEGMENTS   = 40; // liczba pierścieni od środka do brzegu (jak NUM_Z)
	const float radius = std::min(HALF_SIZE_X, HALF_SIZE_Z);

	// Wierzchołki: środek (1) + RING_SEGMENTS * RADIAL_SEGMENTS na pierścieniach
	const int VertexCount = 1 + RING_SEGMENTS * RADIAL_SEGMENTS;
	m_VertexData.ResizeForElems<VertexType>(VertexCount);
	auto* v = &m_VertexData.VertexAt<VertexType>(0);

	// Wierzchołek 0: środek okręgu
	v[0].m_Position = { 0.0f, 0.0f, 0.0f };

	int count = 1;
	for (int r = 1; r <= RING_SEGMENTS; ++r)
	{
		const float t = static_cast<float>(r) / static_cast<float>(RING_SEGMENTS);
		const float currentRadius = t * radius;

		for (int s = 0; s < RADIAL_SEGMENTS; ++s)
		{
			const float angle = (static_cast<float>(s) / static_cast<float>(RADIAL_SEGMENTS)) * 2.0f * 3.14159265f;
			v[count].m_Position = {
				std::cos(angle) * currentRadius,
				0.0f,
				std::sin(angle) * currentRadius
			};
			++count;
		}
	}

	// Indeksy:
	// - pierwszy pierścień to wachlarz trójkątów wokół środka: RADIAL_SEGMENTS * 3
	// - kolejne (RING_SEGMENTS - 1) pierścieni to quady (2 trójkąty): (RING_SEGMENTS - 1) * RADIAL_SEGMENTS * 6
	m_IndexData.clear();
	m_IndexData.reserve(RADIAL_SEGMENTS * 3 + (RING_SEGMENTS - 1) * RADIAL_SEGMENTS * 6);

	// 1. Trójkąty łączące środek (0) z pierwszym pierścieniem
	for (int s = 0; s < RADIAL_SEGMENTS; ++s)
	{
		const unsigned int next = (s + 1) % RADIAL_SEGMENTS;
		const unsigned int currRing = 1 + s;
		const unsigned int nextRing = 1 + next;

		m_IndexData.push_back(0);
		m_IndexData.push_back(nextRing);
		m_IndexData.push_back(currRing);
	}

	// 2. Pasy trójkątów między kolejnymi pierścieniami
	for (int r = 1; r < RING_SEGMENTS; ++r)
	{
		const unsigned int ringStart     = 1 + (r - 1) * RADIAL_SEGMENTS;
		const unsigned int nextRingStart = 1 + r * RADIAL_SEGMENTS;

		for (int s = 0; s < RADIAL_SEGMENTS; ++s)
		{
			const unsigned int next = (s + 1) % RADIAL_SEGMENTS;

			const unsigned int i0 = ringStart + s;
			const unsigned int i1 = ringStart + next;
			const unsigned int i2 = nextRingStart + s;
			const unsigned int i3 = nextRingStart + next;

			// Pierwszy trójkąt
			m_IndexData.push_back(i0);
			m_IndexData.push_back(i1);
			m_IndexData.push_back(i3);

			// Drugi trójkąt
			m_IndexData.push_back(i0);
			m_IndexData.push_back(i3);
			m_IndexData.push_back(i2);
		}
	}

	m_VertexComponents.push_back({ Tilc::Game3D::EVertexComponent::EVC_Position, 3, glGetAttribLocation(Pipeline->m_VertexShader, "VertexPos"), offsetof(Tilc::Game3D::TVertexPosColor, m_Position) / sizeof(v->m_Position.x) });
	SetStrideElemsCount(3);
	CreateVAOAndBuffers<float, GLuint>(VertexCount);
}


TStaticMeshIslandBg::TStaticMeshIslandBg(Tilc::Game3D::OpenGL::TPipeline* Pipeline)
	: Tilc::Game3D::TMesh(Pipeline)
{
	using VertexType = Tilc::Game3D::TVertexPosTex;

	// Liczba quadów (prostokątnych komórek) na siatce: (NUM_X-1)*(NUM_Z-1)
	// Liczba trójkątów składających się na te quady (prostokątnych komórek) na siatce: 2*(NUM_X-1)*(NUM_Z-1)
	// Liczba indeksów dla trybu rysowania GL_TRIANGLES dla trójkątów składających się na te quady (prostokątnych komórek) na siatce: 3*2*(NUM_X-1)*(NUM_Z-1)

	int VertexCount = 4;
	m_VertexData.ResizeForElems<VertexType>(VertexCount);
	auto* v = &m_VertexData.VertexAt<VertexType>(0);
	// LeftTop
	v[0].m_Position = {-1.0f, 1.0f, 0.0f};
	v[0].m_TexCoord = {0.0f, 0.0f};
	// LeftBottom
	v[1].m_Position = {-1.0f, -1.0f, 0.0f};
	v[1].m_TexCoord = {0.0f, 1.0f};
	// RightBottom
	v[2].m_Position = {1.0f, -1.0f, 0.0f};
	v[2].m_TexCoord = {1.0f, 1.0f};
	// RightTop
	v[3].m_Position = {1.0f, 1.0f, 0.0f};
	v[3].m_TexCoord = {1.0f, 0.0f};

	m_IndexData.resize(6);
	m_IndexData.assign({0,1,2,2,3,0});

	m_VertexComponents.push_back({ Tilc::Game3D::EVertexComponent::EVC_Position, 3, glGetAttribLocation(Pipeline->m_VertexShader, "VertexPos"), offsetof(Tilc::Game3D::TVertexPosTex, m_Position) / sizeof(v->m_Position.x) });
	m_VertexComponents.push_back({ Tilc::Game3D::EVertexComponent::EVC_TexCoord, 2, glGetAttribLocation(Pipeline->m_VertexShader, "VertexTexCoord"), offsetof(Tilc::Game3D::TVertexPosTex, m_TexCoord) / sizeof(v->m_Position.x) });

	if (Tilc::GameObject->GetContext()->m_TextureManager3D->RequireResource("Island"))
	{
		m_Textures.push_back({ 0, Tilc::GameObject->GetContext()->m_TextureManager3D->GetResource("Island")->AsGLTexture() });
	}

	SetStrideElemsCount(5);
	CreateVAOAndBuffers<float, GLuint>(VertexCount);
}
