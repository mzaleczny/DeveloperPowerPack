#pragma once

#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include <initializer_list>
#include "Tilc/DllGlobals.h"
#include "Tilc/Utils/Vector.h"

namespace Tilc
{
    template <typename T>
    class TMatrix3
    {
    public:
        // Układ kolumnowy (column-major):
        // Elems[0..2] = kolumna 0, Elems[3..5] = kolumna 1, Elems[6..8] = kolumna 2
        union
        {
            T Elems[9];
            struct
            {
                // first column
                T e11;
                T e21;
                T e31;

                // second column
                T e12;
                T e22;
                T e32;

                // third column
                T e13;
                T e23;
                T e33;
            };
        };

        TMatrix3(bool UnitMatrix = false)
        {
            std::memset(&Elems, 0, sizeof(T) * 9);
            if (UnitMatrix)
            {
                e11 = T(1);
                e22 = T(1);
                e33 = T(1);
            }
        }

        TMatrix3(T DiagonalElem)
        {
            std::memset(&Elems, 0, sizeof(T) * 9);
            e11 = DiagonalElem;
            e22 = DiagonalElem;
            e33 = DiagonalElem;
        }

        TMatrix3(std::initializer_list<T> List)
        {
            std::memset(&Elems, 0, sizeof(T) * 9);
            const T* it{ List.begin() };
            for (size_t i = 0; i < List.size() && i < 9; ++i, ++it)
            {
                Elems[i] = *it;
            }
        }

        TMatrix3<T>& operator=(const TMatrix3<T>& Mat)
        {
            std::memcpy(&Elems, &Mat.Elems, sizeof(T) * 9);
            return *this;
        }

        bool operator==(const TMatrix3<T>& Mat) const
        {
            return std::memcmp(&Elems, &Mat.Elems, sizeof(T) * 9) == 0;
        }

        TMatrix3<T> operator+(const TMatrix3<T>& Mat) const
        {
            TMatrix3<T> Result;
            for (int i = 0; i < 9; ++i)
                Result.Elems[i] = Elems[i] + Mat.Elems[i];
            return Result;
        }

        TMatrix3<T> operator-(const TMatrix3<T>& Mat) const
        {
            TMatrix3<T> Result;
            for (int i = 0; i < 9; ++i)
                Result.Elems[i] = Elems[i] - Mat.Elems[i];
            return Result;
        }

        TMatrix3<T> operator*(T v) const
        {
            TMatrix3<T> Result;
            for (int i = 0; i < 9; ++i)
                Result.Elems[i] = Elems[i] * v;
            return Result;
        }

        TVector3D<T> operator*(const TVector3D<T>& v) const
        {
            return {
                e11 * v.x + e12 * v.y + e13 * v.z,
                e21 * v.x + e22 * v.y + e23 * v.z,
                e31 * v.x + e32 * v.y + e33 * v.z
            };
        }

        TMatrix3<T> operator*(const TMatrix3<T>& Mat) const
        {
            TMatrix3<T> Result;
            for (int col = 0; col < 3; ++col)
            {
                for (int row = 0; row < 3; ++row)
                {
                    Result(row, col) =
                        (*this)(row, 0) * Mat(0, col) +
                        (*this)(row, 1) * Mat(1, col) +
                        (*this)(row, 2) * Mat(2, col);
                }
            }
            return Result;
        }

        TMatrix3<T>& operator*=(const TMatrix3<T>& Mat)
        {
            *this = (*this) * Mat;
            return *this;
        }

        // (wiersz i, kolumna j)
        T& operator()(int i, int j)
        {
            return Elems[j * 3 + i];
        }

        const T& operator()(int i, int j) const
        {
            return Elems[j * 3 + i];
        }

        // Zwraca j-tą kolumnę (ciągła w pamięci)
        TVector3D<T> operator[](int j) const
        {
            return { Elems[j * 3], Elems[j * 3 + 1], Elems[j * 3 + 2] };
        }

        T Det() const
        {
            return
                e11 * (e22 * e33 - e32 * e23) -
                e12 * (e21 * e33 - e31 * e23) +
                e13 * (e21 * e32 - e31 * e22);
        }

        TVector3D<T> GetRow(int i) const
        {
            return { Elems[i], Elems[3 + i], Elems[6 + i] };
        }

        void SetRow(int i, const TVector3D<T>& v)
        {
            Elems[i] = v.x;
            Elems[3 + i] = v.y;
            Elems[6 + i] = v.z;
        }

        TVector3D<T> GetCol(int j) const
        {
            return { Elems[j * 3], Elems[j * 3 + 1], Elems[j * 3 + 2] };
        }

        void SetCol(int j, const TVector3D<T>& v)
        {
            Elems[j * 3] = v.x;
            Elems[j * 3 + 1] = v.y;
            Elems[j * 3 + 2] = v.z;
        }
    };

    template <typename T>
    class TMatrix4
    {
    public:
        // Układ kolumnowy (column-major):
        // Elems[0..3]   = kolumna 0
        // Elems[4..7]   = kolumna 1
        // Elems[8..11]  = kolumna 2
        // Elems[12..15] = kolumna 3 (translacja w x, y, z)
        union
        {
            T Elems[16];
            struct
            {
                // first column
                T e11;
                T e21;
                T e31;
                T e41;

                // second column
                T e12;
                T e22;
                T e32;
                T e42;

                // third column
                T e13;
                T e23;
                T e33;
                T e43;

                // fourth column
                T e14;
                T e24;
                T e34;
                T e44;
            };
        };

        TMatrix4(bool UnitMatrix = false)
        {
            std::memset(&Elems, 0, sizeof(T) * 16);
            if (UnitMatrix)
            {
                e11 = T(1);
                e22 = T(1);
                e33 = T(1);
                e44 = T(1);
            }
        }

        TMatrix4(T DiagonalElem)
        {
            std::memset(&Elems, 0, sizeof(T) * 16);
            e11 = DiagonalElem;
            e22 = DiagonalElem;
            e33 = DiagonalElem;
            e44 = DiagonalElem;
        }

        TMatrix4(std::initializer_list<T> List)
        {
            std::memset(&Elems, 0, sizeof(T) * 16);
            const T* it{ List.begin() };
            for (size_t i = 0; i < List.size() && i < 16; ++i, ++it)
            {
                Elems[i] = *it;
            }
        }

        TMatrix4<T>& operator=(const TMatrix4<T>& Mat)
        {
            std::memcpy(&Elems, &Mat.Elems, sizeof(T) * 16);
            return *this;
        }

        bool operator==(const TMatrix4<T>& Mat) const
        {
            return std::memcmp(&Elems, &Mat.Elems, sizeof(T) * 16) == 0;
        }

        TMatrix4<T> operator+(const TMatrix4<T>& Mat) const
        {
            TMatrix4<T> Result;
            for (int i = 0; i < 16; ++i)
                Result.Elems[i] = Elems[i] + Mat.Elems[i];
            return Result;
        }

        TMatrix4<T> operator-(const TMatrix4<T>& Mat) const
        {
            TMatrix4<T> Result;
            for (int i = 0; i < 16; ++i)
                Result.Elems[i] = Elems[i] - Mat.Elems[i];
            return Result;
        }

        TMatrix4<T> operator*(T v) const
        {
            TMatrix4<T> Result;
            for (int i = 0; i < 16; ++i)
                Result.Elems[i] = Elems[i] * v;
            return Result;
        }

        TVector4D<T> operator*(const TVector4D<T>& v) const
        {
            return {
                e11 * v.x + e12 * v.y + e13 * v.z + e14 * v.w,
                e21 * v.x + e22 * v.y + e23 * v.z + e24 * v.w,
                e31 * v.x + e32 * v.y + e33 * v.z + e34 * v.w,
                e41 * v.x + e42 * v.y + e43 * v.z + e44 * v.w
            };
        }

        TMatrix4<T> operator*(const TMatrix4<T>& Mat) const
        {
            TMatrix4<T> Result;
            for (int col = 0; col < 4; ++col)
            {
                for (int row = 0; row < 4; ++row)
                {
                    Result(row, col) =
                        (*this)(row, 0) * Mat(0, col) +
                        (*this)(row, 1) * Mat(1, col) +
                        (*this)(row, 2) * Mat(2, col) +
                        (*this)(row, 3) * Mat(3, col);
                }
            }
            return Result;
        }

        TMatrix4<T>& operator*=(const TMatrix4<T>& Mat)
        {
            *this = (*this) * Mat;
            return *this;
        }

        // (wiersz i, kolumna j)
        T& operator()(int i, int j)
        {
            return Elems[j * 4 + i];
        }

        const T& operator()(int i, int j) const
        {
            return Elems[j * 4 + i];
        }

        // Zwraca j-tą kolumnę (ciągła w pamięci)
        TVector4D<T> operator[](int j) const
        {
            return { Elems[j * 4], Elems[j * 4 + 1], Elems[j * 4 + 2], Elems[j * 4 + 3] };
        }

        TMatrix3<T> ToMat3() const
        {
            return {
                e11, e21, e31,
                e12, e22, e32,
                e13, e23, e33
            };
        }

        T Det() const
        {
            const T s0 = e11 * e22 - e21 * e12;
            const T s1 = e11 * e32 - e31 * e12;
            const T s2 = e11 * e42 - e41 * e12;
            const T s3 = e21 * e32 - e31 * e22;
            const T s4 = e21 * e42 - e41 * e22;
            const T s5 = e31 * e42 - e41 * e32;

            const T c5 = e33 * e44 - e43 * e34;
            const T c4 = e23 * e44 - e43 * e24;
            const T c3 = e23 * e34 - e33 * e24;
            const T c2 = e13 * e44 - e43 * e14;
            const T c1 = e13 * e34 - e33 * e14;
            const T c0 = e13 * e24 - e23 * e14;

            return s0 * c5 - s1 * c4 + s2 * c3 + s3 * c2 - s4 * c1 + s5 * c0;
        }

        TVector4D<T> GetCol(int j) const
        {
            return { Elems[j * 4], Elems[j * 4 + 1], Elems[j * 4 + 2], Elems[j * 4 + 3] };
        }

        void SetCol(int j, const TVector4D<T>& v)
        {
            Elems[j * 4]     = v.x;
            Elems[j * 4 + 1] = v.y;
            Elems[j * 4 + 2] = v.z;
            Elems[j * 4 + 3] = v.w;
        }

        TVector4D<T> GetRow(int i) const
        {
            return { Elems[i], Elems[4 + i], Elems[8 + i], Elems[12 + i] };
        }

        void SetRow(int i, const TVector4D<T>& v)
        {
            Elems[i]      = v.x;
            Elems[4 + i]  = v.y;
            Elems[8 + i]  = v.z;
            Elems[12 + i] = v.w;
        }
    };

    template <typename T>
    std::ostream& operator<<(std::ostream& Stream, const TMatrix3<T>& m)
    {
        for (int row = 0; row < 3; ++row)
        {
            Stream << std::setw(10) << std::setprecision(4) << m(row, 0)
                   << std::setw(10) << std::setprecision(4) << m(row, 1)
                   << std::setw(10) << std::setprecision(4) << m(row, 2) << std::endl;
        }
        return Stream;
    }

    template <typename T>
    std::ostream& operator<<(std::ostream& Stream, const TMatrix4<T>& m)
    {
        for (int row = 0; row < 4; ++row)
        {
            Stream << std::setw(10) << std::setprecision(4) << m(row, 0)
                   << std::setw(10) << std::setprecision(4) << m(row, 1)
                   << std::setw(10) << std::setprecision(4) << m(row, 2)
                   << std::setw(10) << std::setprecision(4) << m(row, 3) << std::endl;
        }
        return Stream;
    }

    // Translation
    DECLSPEC TMatrix4<float> Translate(const TMatrix4<float>& Source, const TVector3D<float>& v);
    // Rotation Angle is in Radians
    DECLSPEC TMatrix4<float> RotateAroundXAxis(const TMatrix4<float>& Source, float Angle);
    DECLSPEC TMatrix4<float> RotateAroundYAxis(const TMatrix4<float>& Source, float Angle);
    DECLSPEC TMatrix4<float> RotateAroundZAxis(const TMatrix4<float>& Source, float Angle);
    DECLSPEC TMatrix4<float> RotateAroundVector(const TMatrix4<float>& Source, float Angle, const TVector3D<float>& v);
    // Scale
    DECLSPEC TMatrix4<float> Scale(const TMatrix4<float>& Source, const TVector3D<float>& v);

    DECLSPEC TMatrix4<float> LookAtRH(const TVector3D<float>& Eye, const TVector3D<float>& Center, const TVector3D<float>& Up);
    DECLSPEC TMatrix4<float> LookAtLH(const TVector3D<float>& Eye, const TVector3D<float>& Center, const TVector3D<float>& Up);
    DECLSPEC TMatrix4<float> LookAt(const TVector3D<float>& Eye, const TVector3D<float>& Center, const TVector3D<float>& Up);

    DECLSPEC TMatrix4<float> Ortho(unsigned char force_depth_zero_to_one, float left, float right, float bottom, float top, float near = 0.1f, float far = 100.0f);
    DECLSPEC TMatrix4<float> Frustum(float left, float right, float bottom, float top, float near = 0.1f, float far = 100.0f);
    // fovy - in degrees
    DECLSPEC TMatrix4<float> Perspective(float fovy, float aspect, float near = 0.1f, float far = 100.0f);
}