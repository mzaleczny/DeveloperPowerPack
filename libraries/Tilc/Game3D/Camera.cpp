#include "Tilc/Game3D/Camera.h"
#include "Tilc/Utils/Math.h"
#include <iostream>

Tilc::Game3D::TCamera::TCamera()
{
}

Tilc::Game3D::TCamera::TCamera(const Tilc::TVector3D<float>& Position, const Tilc::TVector3D<float>& Right, const Tilc::TVector3D<float>& Up)
{
	m_Position = Position;
	m_Right = Right;
	m_Up = Up;
	Rotate(0.0f, 0.0f);
}

void Tilc::Game3D::TCamera::Rotate(float dx, float dy)
{
	// we want camera move by mouse move as in Unreal Engine
	m_XAngle += MouseSensitivity * dy;
	m_YAngle += MouseSensitivity * dx;

	glm::quat qx = glm::angleAxis(static_cast<float>(DEG_TO_RAD(m_XAngle)), glm::vec3(m_Right.x, m_Right.y, m_Right.z));
	glm::quat qy = glm::angleAxis(static_cast<float>(DEG_TO_RAD(m_YAngle)), glm::vec3(m_Up.x, m_Up.y, m_Up.z));
	m_Rotation = normalize(qx * qy);
}

void Tilc::Game3D::TCamera::Move(ECameraDirection Direction, float DeltaTime)
{
	// W układzie kolumnowym osie widoku znajdują się w kolumnach macierzy
	Tilc::TVector3D<float> Right{ m_ViewMatrix.GetCol(0) };
	Tilc::TVector3D<float> Forward{ m_ViewMatrix.GetCol(2) };
	Tilc::TVector3D<float> DirectionVec;
	switch (Direction)
	{
	case ECameraDirection::Forward:
		DirectionVec = -Forward;
		break;
	case ECameraDirection::Backward:
		DirectionVec = Forward;
		break;
	case ECameraDirection::Left:
		DirectionVec = -Right;
		break;
	case ECameraDirection::Right:
		DirectionVec = Right;
		break;
	}

	m_Position += DirectionVec * DeltaTime * CameraSpeed;
}

void Tilc::Game3D::TCamera::LookAt(const Tilc::TVector3D<float>& Target, const Tilc::TVector3D<float>& WorldUp)
{
	Tilc::TVector3D<float> F = (Target - m_Position).Normalize();
	Tilc::TVector3D<float> B = -F;
	m_Right = Tilc::CrossProduct(F, WorldUp).Normalize();
	m_Up = Tilc::CrossProduct(m_Right, F).Normalize();
	m_Target = Target;

	float tx = -(m_Right.x * m_Position.x + m_Right.y * m_Position.y + m_Right.z * m_Position.z);
	float ty = -(m_Up.x * m_Position.x + m_Up.y * m_Position.y + m_Up.z * m_Position.z);
	float tz = -(B.x * m_Position.x + B.y * m_Position.y + B.z * m_Position.z);

	// Kolumna 0 (Right)
	m_ViewMatrix.Elems[0]  = m_Right.x;
	m_ViewMatrix.Elems[1]  = m_Up.x;
	m_ViewMatrix.Elems[2]  = B.x;
	m_ViewMatrix.Elems[3]  = 0.0f;

	// Kolumna 1 (Up)
	m_ViewMatrix.Elems[4]  = m_Right.y;
	m_ViewMatrix.Elems[5]  = m_Up.y;
	m_ViewMatrix.Elems[6]  = B.y;
	m_ViewMatrix.Elems[7]  = 0.0f;

	// Kolumna 2 (Backward)
	m_ViewMatrix.Elems[8]  = m_Right.z;
	m_ViewMatrix.Elems[9]  = m_Up.z;
	m_ViewMatrix.Elems[10] = B.z;
	m_ViewMatrix.Elems[11] = 0.0f;

	// Kolumna 3 (translacja)
	m_ViewMatrix.Elems[12] = tx;
	m_ViewMatrix.Elems[13] = ty;
	m_ViewMatrix.Elems[14] = tz;
	m_ViewMatrix.Elems[15] = 1.0f;
}

Tilc::TMatrix4<float>& Tilc::Game3D::TCamera::UpdateViewMatrix()
{
	m_ViewMatrix = QuatToMatrix4(m_Rotation) * Translate(TMatrix4<float>(true), -m_Position);
	return m_ViewMatrix;
}

Tilc::TMatrix4<float> Tilc::Game3D::TCamera::QuatToMatrix4(glm::quat q)
{
	const glm::mat4 m = static_cast<glm::mat4>(q);
	return {
		// kolumna 0
		m[0][0], m[0][1], m[0][2], m[0][3],
		// kolumna 1
		m[1][0], m[1][1], m[1][2], m[1][3],
		// kolumna 2
		m[2][0], m[2][1], m[2][2], m[2][3],
		// kolumna 3
		m[3][0], m[3][1], m[3][2], m[3][3]
	};
}