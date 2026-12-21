#include <SDL3/SDL.h>
#include "Tilc/Game2D/Sprite/DirectionalAnimation.h"

#include "Tilc/Globals.h"
#include "Tilc/Game2D/Sprite/SpriteSheet.h"

void Tilc::Game2D::Sprite::TDirectionalAnimation::FrameStep()
{
	if (m_FrameStart != m_FrameEnd)
	{
		if (m_FrameStart < m_FrameEnd)
		{
			++m_FrameCurrent;
		}
		else
		{
			--m_FrameCurrent;
		}
	}
	if ((m_FrameStart < m_FrameEnd && m_FrameCurrent > m_FrameEnd) || (m_FrameStart > m_FrameEnd && m_FrameCurrent < m_FrameEnd))
	{
		if (m_Loop)
		{
			m_FrameCurrent = m_FrameStart;
			return;
		}
		m_FrameCurrent = m_FrameEnd;
		SDL_Log("Pause");
		Pause();
	}
}

void Tilc::Game2D::Sprite::TDirectionalAnimation::CropSprite()
{
	int FrameStep;
	switch (m_SpriteSheet->GetDirection())
	{
	case EDirection::Left:
		if (m_MoveLeftRightShared)
		{
			FrameStep = -1;
		}
		else
		{
			FrameStep = 1;
		}
	case EDirection::Right:
		FrameStep = 1;
	case EDirection::Top:
		if (m_MoveTopBottomShared)
		{
			FrameStep = -1;
		}
		else
		{
			FrameStep = 1;
		}
	case EDirection::Bottom:
		FrameStep = 1;
    default:
        FrameStep = 0;
    }
	SDL_FRect SpriteRect = m_SpriteSheet->GetSpriteDestFRect();
	SDL_FRect Rect;
	// Jeśli klatki animacji są w jednym wierszu
	if (m_FrameRow >= 0)
	{
		// to ustawiamy Recta w obrębie tego wiersza
		Rect = {
			SpriteRect.w * m_FrameCurrent,
			SpriteRect.h * (m_FrameRow + FrameStep),
			SpriteRect.w,
			SpriteRect.h
		};
	}
	else
	{
		// w przeciwnym razie musimy wyliczyć poprawne położenie w SpriteSheecie
		int Col = m_FrameCurrent % m_SpriteSheet->GetSheetCols();
		int Row = m_FrameCurrent / m_SpriteSheet->GetSheetCols();
		Rect = {
			SpriteRect.w * Col,
			SpriteRect.h * Row,
			SpriteRect.w,
			SpriteRect.h
		};
	}
	m_SpriteSheet->SetSpriteSrcFRect(Rect);
}

void Tilc::Game2D::Sprite::TDirectionalAnimation::ReadIn(std::stringstream& Stream)
{
	Stream >> m_FrameStart >> m_FrameEnd;
	std::string FrameRow;
	Stream >> FrameRow;
	// Jeśli FrameRow == "*", to mamy rozbite klatki animacji na wiele wierszy
	if (FrameRow == "*")
	{
		m_FrameRow = -1;
	}
	else
	{
		m_FrameRow = std::stoi(FrameRow);
	}
	Stream >> m_FrameTime >> m_FrameActionStart >> m_FrameActionEnd;
}
