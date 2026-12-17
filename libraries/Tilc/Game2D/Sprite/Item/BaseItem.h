#pragma once
#include "Tilc/Game2D/Sprite/CommonTypes.h"
#include "Tilc/Game2D/Entity.h"
#include "Tilc/Game2D/Sprite/SpriteSheet.h"
#include "Tilc/Utils/ExtString.h"
#include "Tilc/Utils/Vector.h"
#include "SDL3/SDL.h"

namespace Tilc::Game2D::Sprite
{
	class TBaseItem : public TEntityBase
	{
		friend class Tilc::Game2D::TEntityManager;
	public:
		TBaseItem(std::string ItemName = "BaseItem");
		virtual ~TBaseItem();
		virtual void Move(const EDirection& Direction) {};
		void GetDamage(const int Damage);
		void Load(const Tilc::TExtString& FileName);
		virtual void OnEntityCollision(TEntityBase* Collider, bool CheckAttackBoundingRect) override;
		virtual void Update(float DeltaTime) override;
		virtual void Draw(SDL_Surface* Destination) override
		{
			m_SpriteSheet.Draw(Destination);
		}
		virtual void Render(SDL_Renderer* Renderer) override
		{
			SDL_FRect DestRect {m_Position.x, m_Position.y, m_Size.x, m_Size.y};
			m_SpriteSheet.Render(Renderer, &DestRect);
		}

	protected:
		void UpdateAttackBoundingBox();
		void Animate();
		TSpriteSheet m_SpriteSheet;
		int m_HitPoints;
	};
}
