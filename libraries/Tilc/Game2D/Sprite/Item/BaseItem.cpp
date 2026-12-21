#include "Tilc/Game2D/Sprite/Item/BaseItem.h"
#include "Tilc/Game2D/Sprite/BaseAnimation.h"
#include "Tilc/Game2D/EntityManager.h"
#include "Tilc/Utils/FileUtils.h"
#include "Tilc/Game.h"
#include <string>
#include <sstream>
#include <math.h>

Tilc::Game2D::Sprite::TBaseItem::TBaseItem(std::string ItemName)
	: m_HitPoints(10)
{
	m_Name = ItemName;
}

Tilc::Game2D::Sprite::TBaseItem::~TBaseItem()
{
}

void Tilc::Game2D::Sprite::TBaseItem::GetDamage(const int Damage)
{
	if (m_State == EEntityState::Die || m_State == EEntityState::Hurt)
	{
		return;
	}
	m_HitPoints = (m_HitPoints - Damage > 0 ? m_HitPoints - Damage : 0);
	if (m_HitPoints)
	{
		SetState(EEntityState::Hurt);
	}
	else
	{
		SetState(EEntityState::Die);
	}
}

void Tilc::Game2D::Sprite::TBaseItem::Load(const Tilc::TExtString& FileName)
{
	Tilc::TCFile File((Tilc::WorkingDirectory + "/data/" + FileName).c_str());
	Tilc::TExtString Line;
	int LineNumber = 0;
	if (File.m_File)
	{
		while (File.ReadLine(Line))
		{
			++LineNumber;
			if (Line[0] == '#')
			{
				continue;
			}
			std::stringstream KeyStream(Line);
			std::string Type;
			KeyStream >> Type;
			if (Type == "Name")
			{
				KeyStream >> m_Name;
			}
			else if (Type == "Spritesheet")
			{
				std::string Path;
				KeyStream >> Path;
				m_SpriteSheet.LoadSheet(Path);
			}
			else if (Type == "Hitpoints")
			{
				KeyStream >> m_HitPoints;
			}
			else if (Type == "BoundingBox")
			{
				float BoundingBoxWidth;
				float BoundingBoxHeight;
				KeyStream >> BoundingBoxWidth >> BoundingBoxHeight;
				SetSize(BoundingBoxWidth, BoundingBoxHeight);
			}
			else
			{
				SDL_Log("ERROR! Unknown type '%s' in character file %s in line %d\n", Type.c_str(), FileName.c_str(), LineNumber);
			}
		}

	}
}

void Tilc::Game2D::Sprite::TBaseItem::OnEntityCollision(TEntityBase* Collider, bool CheckAttackBoundingRect)
{
	if (m_State == EEntityState::Die)
	{
		return;
	}
}

void Tilc::Game2D::Sprite::TBaseItem::Update(float DeltaTime)
{
	TEntityBase::Update(DeltaTime);

	if (!m_SpriteSheet.GetCurrentAnimation()->IsPlaying() && m_SpriteSheet.GetCurrentAnimation()->IsAtEnd())
	{
		SetState(EEntityState::Die);
	}

	if (m_State == EEntityState::Die)
	{
		m_EntityManager->Remove(m_Id);
	}
	m_SpriteSheet.Update(DeltaTime);
}

void Tilc::Game2D::Sprite::TBaseItem::Animate()
{
	EEntityState State = m_State;
	if (m_SpriteSheet.HasAnimation("Default"))
	{
		m_SpriteSheet.SetAnimation("Default", true, true);
	}
}
