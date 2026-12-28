#pragma once
#include "Tilc/DllGlobals.h"
#include "Tilc/Utils/ExtString.h"
#include <unordered_map>
#include <vector>
#include <thread>
#include <mutex>
#include "Tilc/Window.h"
#include "Tilc/StateManager.h"
#include "Tilc/GameState.h"
#include "Tilc/Game3D/Light.h"
#include <Tilc/Resources/ResourceManager.h>
#include "SDL3/SDL.h"
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_mixer/SDL_mixer.h>

namespace Tilc
{
	class TWindow;
	namespace Audio
	{
		class TMusic;
	}
	namespace Resources
	{
		class TResourceTexture;
		class TTextureManager;
	}
	namespace Game2D
	{
		class TEntityManager;
		class TWorld2D;
	}
	namespace Game3D
	{
		class TWorld3D;
		class TCamera;
		namespace Resources
		{
			class TResourceTexture3D;
			class TTextureManager;
		}
	}
	namespace Gui
	{
        class TClipboard;
        class TCursor;
        class TCaret;
        class TFont;
        class TTheme;
	}

	extern DECLSPEC TExtString WorkingDirectory;

	struct DECLSPEC TSharedContext
	{
		TSharedContext()
		{
		}
		TStateManager m_StateManager;
		// Aktualnie przetwarzane okno
        TWindow* m_Window{};
		TEventManager* m_EventManager{};
		Tilc::Resources::TTextureManager* m_TextureManager{};
		Tilc::Game3D::Resources::TTextureManager* m_TextureManager3D{};
		Tilc::Game2D::TWorld2D* m_World2D{};
		Tilc::Game2D::TEntityManager* m_EntityManager{};
		Tilc::Game3D::TWorld3D* m_World3D{};
        Tilc::Gui::TTheme* m_Theme{};
        Tilc::Gui::TCursor* m_Cursor{};
        // karetka - migający wskaźnik w polu tekstowym
        Tilc::Gui::TCaret* m_Caret{};
        Tilc::Gui::TClipboard* m_Clipboard{};
        Tilc::Audio::TMusic* m_Music{};
        std::unordered_map<TExtString, Tilc::Gui::TFont*> m_Fonts;
        MIX_Mixer* m_MixMixer{};
		std::unordered_map<Tilc::TExtString, std::pair<MIX_Audio*, MIX_Track*>> m_Tracks{};
		int m_CurrentCamera = -1;
        std::mutex m_Mutex;
	};

	enum class EGameType
	{
		Game2D,
		Game3D
	};

	class DECLSPEC TGame
	{
	public:
        TWindow* m_Window{ nullptr };
		// Lista utworzonych okien, kiedy każde z nich jest przetwarzane pod kątem HandleEvent(), Update(), Render(), LateUpdate()
		// to do zmiennej m_Window jest przypisywane to przetwarzane okno z tego wektora.
		std::vector<TWindow*> m_AllSystemWindows{};
		TGameState m_State{};
        Uint64 m_LastFrameDuration{};
        Uint64 m_TotalElapsed{};
        float m_LastFrameMilliseconds{}; // Time in milliseconds of last frame processing
        float m_LastFrameDeltaTime{}; // Time in seconds of last frame processing
        EGameType m_GameType{};

		TGame(EGameType GameType = EGameType::Game2D);
		virtual ~TGame();

        void LoadFontsFromConfig(Tilc::TExtString FontResource);

		virtual void OnInitialize()
        {
            LoadFontsFromConfig(WorkingDirectory + "data/Fonts.cfg");
        };
		void Update();
		virtual void Render();

		Tilc::Gui::TFont* AddFont(const Tilc::TExtString& Key, Tilc::TExtString FontFilename, float Size, bool FromFile = true);
        Tilc::Gui::TFont* GetFont(Tilc::TExtString& Key)
		{
			return m_Context.m_Fonts[Key];
		}
        Tilc::Gui::TFont* GetFont(const char* Key)
		{
			return m_Context.m_Fonts[Key];
		}

		Tilc::Game3D::TCamera* AddCamera(const Tilc::TVector3D<float>& Position, const Tilc::TVector3D<float>& Right, const Tilc::TVector3D<float>& Up);
		inline Tilc::Game3D::TCamera* GetCamera(int i);
		void SetCurrentCamera(int i)
		{
			m_Context.m_CurrentCamera = i;
		}
		Tilc::Game3D::TCamera* GetCurrentCamera();

		void LateUpdate();
		EStateType GetCurrentState();
		void SwitchToState(Tilc::EStateType StateType)
		{
			m_Context.m_StateManager.SwitchTo(StateType);
		}

		inline TSharedContext* GetContext() { return &m_Context; }

		void AddLight(Tilc::Game3D::ELightType LightType, Tilc::Game3D::TLight* Light);
		void DoLighting(Tilc::Game3D::TMesh* Mesh);
		void ApplyLightingStuffToShaderCode(Tilc::TExtString& Code);
        void InitGuiMode();
        void CreateCursor();
        void CreateCaret();
        void CreateClipboard();
		void SetActiveWindow(size_t Index)
		{
			if (Index < m_AllSystemWindows.size())
			{
				m_Window = m_AllSystemWindows[Index];
				m_Context.m_Window = m_Window;
			}
		}
		void SetActiveWindow(Tilc::TWindow* Window)
		{
			m_Window = Window;
			m_Context.m_Window = m_Window;
		}
		void SetActiveWindow(SDL_Window* Window);
	protected:
		TSharedContext m_Context;
	};

	extern DECLSPEC TGame* GameObject;
}
