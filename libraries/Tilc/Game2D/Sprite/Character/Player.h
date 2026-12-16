#pragma once
#include "Tilc/Game2D/Sprite/Character/Character.h"

namespace Tilc
{
	class TEventDetails;
}

namespace Tilc::Game2D::Sprite
{
	class TPlayer : public TCharacter
	{
	public:
		TPlayer();
		~TPlayer();
		virtual void OnEntityCollision(TEntityBase* Collider, bool Attack) override;
		virtual void Update(float DeltaTime) override;
		void InputHandler(TEventDetails* Details);
		virtual bool IsMovingLeft() override
		{
			int numKeys = 0;
			const bool* keyStates = SDL_GetKeyboardState(&numKeys);
			return keyStates[SDL_SCANCODE_LEFT];
		}
		virtual bool IsMovingRight() override
		{
			int numKeys = 0;
			const bool* keyStates = SDL_GetKeyboardState(&numKeys);
			return keyStates[SDL_SCANCODE_RIGHT];
		}
		virtual bool IsMovingUp() override
		{
			int numKeys = 0;
			const bool* keyStates = SDL_GetKeyboardState(&numKeys);
			return keyStates[SDL_SCANCODE_UP];
		}
		virtual bool IsMovingDown() override
		{
			int numKeys = 0;
			const bool* keyStates = SDL_GetKeyboardState(&numKeys);
			return keyStates[SDL_SCANCODE_DOWN];
		}
	};
}
