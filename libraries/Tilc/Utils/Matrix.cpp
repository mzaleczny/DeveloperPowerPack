#include "Tilc/Utils/Matrix.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include <cstring>

Tilc::TMatrix4<float> Tilc::Translate(const Tilc::TMatrix4<float>& Source, const Tilc::TVector3D<float>& v)
{
    Tilc::TMatrix4<float> Result(Source);
    Result.SetCol(3, Source.GetCol(0) * v.x + Source.GetCol(1) * v.y + Source.GetCol(2) * v.z + Source.GetCol(3));
    return Result;
}

Tilc::TMatrix4<float> Tilc::RotateAroundXAxis(const Tilc::TMatrix4<float>& Source, float Angle)
{
    const float c = std::cos(Angle);
    const float s = std::sin(Angle);

    // Kolumnowo: kol0, kol1, kol2, kol3
    const Tilc::TMatrix4<float> Rotate = {
        1.0f,  0.0f,  0.0f, 0.0f,
        0.0f,  c,    -s,    0.0f,
        0.0f,  s,     c,    0.0f,
        0.0f,  0.0f,  0.0f, 1.0f
    };

    return Source * Rotate;
}

Tilc::TMatrix4<float> Tilc::RotateAroundYAxis(const Tilc::TMatrix4<float>& Source, float Angle)
{
    const float c = std::cos(Angle);
    const float s = std::sin(Angle);

    // Kolumnowo: kol0, kol1, kol2, kol3
    const Tilc::TMatrix4<float> Rotate = {
        c,     0.0f,  s,    0.0f,
        0.0f,  1.0f,  0.0f, 0.0f,
       -s,     0.0f,  c,    0.0f,
        0.0f,  0.0f,  0.0f, 1.0f
    };

    return Source * Rotate;
}

Tilc::TMatrix4<float> Tilc::RotateAroundZAxis(const Tilc::TMatrix4<float>& Source, float Angle)
{
    const float c = std::cos(Angle);
    const float s = std::sin(Angle);

    // Kolumnowo: kol0, kol1, kol2, kol3
    const Tilc::TMatrix4<float> Rotate = {
        c,    -s,    0.0f, 0.0f,
        s,     c,    0.0f, 0.0f,
        0.0f,  0.0f, 1.0f, 0.0f,
        0.0f,  0.0f, 0.0f, 1.0f
    };

    return Source * Rotate;
}

Tilc::TMatrix4<float> Tilc::RotateAroundVector(const Tilc::TMatrix4<float>& Source, float Angle, const Tilc::TVector3D<float>& v)
{
    const float c = std::cos(Angle);
    const float s = std::sin(Angle);

    Tilc::TVector3D<float> axis{ v };
    axis.Normalize();
    const Tilc::TVector3D<float> temp = axis * (1.0f - c);

    // Kolumnowy wzór Rodriguesa (kolumna po kolumnie)
    const Tilc::TMatrix4<float> Rotate = {
        // kolumna 0
        c + temp.x * axis.x,
        temp.y * axis.x - s * axis.z,
        temp.z * axis.x + s * axis.y,
        0.0f,

        // kolumna 1
        temp.x * axis.y + s * axis.z,
        c + temp.y * axis.y,
        temp.z * axis.y - s * axis.x,
        0.0f,

        // kolumna 2
        temp.x * axis.z - s * axis.y,
        temp.y * axis.z + s * axis.x,
        c + temp.z * axis.z,
        0.0f,

        // kolumna 3
        0.0f,
        0.0f,
        0.0f,
        1.0f
    };

    return Source * Rotate;
}

Tilc::TMatrix4<float> Tilc::Scale(const TMatrix4<float>& Source, const TVector3D<float>& v)
{
    Tilc::TMatrix4<float> Result(Source);
    Result.e11 = Result.e11 * v.x;
    Result.e22 = Result.e22 * v.y;
    Result.e33 = Result.e33 * v.z;
    return Result;
}

Tilc::TMatrix4<float> Tilc::LookAtRH(const Tilc::TVector3D<float>& Eye, const Tilc::TVector3D<float>& Center, const Tilc::TVector3D<float>& Up)
{
    const Tilc::TVector3D<float> f(Tilc::Normalize(Center - Eye));
    const Tilc::TVector3D<float> s(Tilc::Normalize(Tilc::CrossProduct(f, Up)));
    const Tilc::TVector3D<float> u(Tilc::CrossProduct(s, f));

    Tilc::TMatrix4<float> Result(true);
    // kolumna 0
    Result.Elems[0]  = s.x;
    Result.Elems[1]  = u.x;
    Result.Elems[2]  = -f.x;
    // kolumna 1
    Result.Elems[4]  = s.y;
    Result.Elems[5]  = u.y;
    Result.Elems[6]  = -f.y;
    // kolumna 2
    Result.Elems[8]  = s.z;
    Result.Elems[9]  = u.z;
    Result.Elems[10] = -f.z;
    // kolumna 3 (translacja)
    Result.Elems[12] = -Tilc::DotProduct(s, Eye);
    Result.Elems[13] = -Tilc::DotProduct(u, Eye);
    Result.Elems[14] =  Tilc::DotProduct(f, Eye);
    return Result;
}

Tilc::TMatrix4<float> Tilc::LookAtLH(const Tilc::TVector3D<float>& Eye, const Tilc::TVector3D<float>& Center, const Tilc::TVector3D<float>& Up)
{
    const Tilc::TVector3D<float> f(Tilc::Normalize(Center - Eye));
    const Tilc::TVector3D<float> s(Tilc::Normalize(Tilc::CrossProduct(Up, f)));
    const Tilc::TVector3D<float> u(Tilc::CrossProduct(f, s));

    Tilc::TMatrix4<float> Result(true);
    // kolumna 0
    Result.Elems[0]  = s.x;
    Result.Elems[1]  = u.x;
    Result.Elems[2]  = f.x;
    // kolumna 1
    Result.Elems[4]  = s.y;
    Result.Elems[5]  = u.y;
    Result.Elems[6]  = f.y;
    // kolumna 2
    Result.Elems[8]  = s.z;
    Result.Elems[9]  = u.z;
    Result.Elems[10] = f.z;
    // kolumna 3 (translacja)
    Result.Elems[12] = -Tilc::DotProduct(s, Eye);
    Result.Elems[13] = -Tilc::DotProduct(u, Eye);
    Result.Elems[14] = -Tilc::DotProduct(f, Eye);
    return Result;
}

Tilc::TMatrix4<float> Tilc::LookAt(const Tilc::TVector3D<float>& Eye, const Tilc::TVector3D<float>& Center, const Tilc::TVector3D<float>& Up)
{
    return LookAtRH(Eye, Center, Up);
}

Tilc::TMatrix4<float> Tilc::Ortho(unsigned char force_depth_zero_to_one, float left, float right, float bottom, float top, float near, float far)
{
    Tilc::TMatrix4<float> Result;
    std::memset(Result.Elems, 0, sizeof(Result.Elems));

    if (!force_depth_zero_to_one)
    {
        // OpenGL: głębia w [-1, 1]
        Result.Elems[0]  = 2.0f / (right - left);
        Result.Elems[5]  = 2.0f / (top - bottom);
        Result.Elems[10] = -2.0f / (far - near);
        Result.Elems[12] = -(right + left) / (right - left);
        Result.Elems[13] = -(top + bottom) / (top - bottom);
        Result.Elems[14] = -(far + near) / (far - near);
        Result.Elems[15] = 1.0f;
    }
    else
    {
        // Vulkan: głębia w [0, 1]
        Result.Elems[0]  = 2.0f / (right - left);
        Result.Elems[5]  = 2.0f / (top - bottom);
        Result.Elems[10] = 1.0f / (near - far);
        Result.Elems[12] = -(right + left) / (right - left);
        Result.Elems[13] = -(top + bottom) / (top - bottom);
        Result.Elems[14] = -near / (far - near);
        Result.Elems[15] = 1.0f;
    }

    return Result;
}

Tilc::TMatrix4<float> Tilc::Frustum(float left, float right, float bottom, float top, float near, float far)
{
    Tilc::TMatrix4<float> Result;
    std::memset(Result.Elems, 0, sizeof(Result.Elems));

    Result.Elems[0]  = 2.0f * near / (right - left);
    Result.Elems[5]  = 2.0f * near / (top - bottom);
    Result.Elems[8]  = (right + left) / (right - left);
    Result.Elems[9]  = (top + bottom) / (top - bottom);
    Result.Elems[10] = -(far + near) / (far - near);
    Result.Elems[11] = -1.0f;
    Result.Elems[14] = -2.0f * far * near / (far - near);

    return Result;
}

Tilc::TMatrix4<float> Tilc::Perspective(float fovy, float aspect, float near, float far)
{
    Tilc::TMatrix4<float> Result;
    std::memset(Result.Elems, 0, sizeof(Result.Elems));

    const float radians = static_cast<float>(fovy * M_PI / 180.0);
    const float tan_half_fovy = std::tan(radians / 2.0f);

    Result.Elems[0]  = 1.0f / (tan_half_fovy * aspect);
    Result.Elems[5]  = 1.0f / tan_half_fovy;
    Result.Elems[10] = -(far + near) / (far - near);
    Result.Elems[11] = -1.0f;
    Result.Elems[14] = -2.0f * far * near / (far - near);

    return Result;
}