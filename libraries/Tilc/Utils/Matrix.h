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
        union
        {
            T Elems[9];
            struct
            {
                // first row
                T e11;
                T e12;
                T e13;

                // second row
                T e21;
                T e22;
                T e23;

                // third row
                T e31;
                T e32;
                T e33;
            };
        };

        TMatrix3(bool UnitMatrix = false)
        {
            std::memset(&Elems, 0, sizeof(T) * 9);
            if (UnitMatrix)
            {
                e11 = 1;
                e22 = 1;
                e33 = 1;
            }
        };

        TMatrix3(T DiagonalElem)
        {
            std::memset(&Elems, 0, sizeof(T) * 9);
            e11 = DiagonalElem;
            e22 = DiagonalElem;
            e33 = DiagonalElem;
        };

        TMatrix3(std::initializer_list<T> List)
        {
            const T* it{ List.begin() };
            int i = 0;
            for (int i = 0; i < List.size() && i < 9; ++i, ++it)
            {
                Elems[i] = *it;
            }
        }

        TMatrix3<T>& operator=(const TMatrix3<T>& Mat)
        {
            std::memcpy(&Elems, &Mat.Elems, sizeof(T) * 9);
            return *this;
        }

        bool operator==(const TMatrix3<T> Mat)
        {
            return std::memcmp(&Elems, &Mat.Elems, sizeof(T) * 9) == 0;
        }

        TMatrix3<T> operator+(const TMatrix3<T>& Mat)
        {
            return {
                e11 + Mat.e11, e12 + Mat.e12, e13 + Mat.e13,
                e21 + Mat.e21, e22 + Mat.e22, e23 + Mat.e23,
                e31 + Mat.e31, e32 + Mat.e32, e33 + Mat.e33
            };
        }

        TMatrix3<T> operator-(const TMatrix3<T>& Mat)
        {
            return {
                e11 - Mat.e11, e12 - Mat.e12, e13 - Mat.e13,
                e21 - Mat.e21, e22 - Mat.e22, e23 - Mat.e23,
                e31 - Mat.e31, e32 - Mat.e32, e33 - Mat.e33
            };
        }

        TMatrix3<T> operator*(float v)
        {
            return {
                e11 * v, e12 * v, e13 * v,
                e21 * v, e22 * v, e23 * v,
                e31 * v, e32 * v, e33 * v
            };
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
            return {
                e11 * Mat.e11 + e12 * Mat.e21 + e13 * Mat.e31,
                e11 * Mat.e12 + e12 * Mat.e22 + e13 * Mat.e32,
                e11 * Mat.e13 + e12 * Mat.e23 + e13 * Mat.e33,

                e21 * Mat.e11 + e22 * Mat.e21 + e23 * Mat.e31,
                e21 * Mat.e12 + e22 * Mat.e22 + e23 * Mat.e32,
                e21 * Mat.e13 + e22 * Mat.e23 + e23 * Mat.e33,

                e31 * Mat.e11 + e32 * Mat.e21 + e33 * Mat.e31,
                e31 * Mat.e12 + e32 * Mat.e22 + e33 * Mat.e32,
                e31 * Mat.e13 + e32 * Mat.e23 + e33 * Mat.e33
            };
        }

        TMatrix3<T> operator*=(const TMatrix3<T>& Mat)
        {
            e11 = e11 * Mat.e11 + e12 * Mat.e21 + e13 * Mat.e31;
            e12 = e11 * Mat.e12 + e12 * Mat.e22 + e13 * Mat.e32;
            e13 = e11 * Mat.e13 + e12 * Mat.e23 + e13 * Mat.e33;

            e21 = e21 * Mat.e11 + e22 * Mat.e21 + e23 * Mat.e31;
            e22 = e21 * Mat.e12 + e22 * Mat.e22 + e23 * Mat.e32;
            e23 = e21 * Mat.e13 + e22 * Mat.e23 + e23 * Mat.e33;

            e31 = e31 * Mat.e11 + e32 * Mat.e21 + e33 * Mat.e31;
            e32 = e31 * Mat.e12 + e32 * Mat.e22 + e33 * Mat.e32;
            e33 = e31 * Mat.e13 + e32 * Mat.e23 + e33 * Mat.e33;
        }

        float& operator()(int i, int j)
        {
            return Elems[i * 3 + j];
        }

        const float& operator()(int i, int j) const
        {
            return Elems[i * 3 + j];
        }

        TVector3D<T>& operator[](int j)
        {
            return TVector3D<T>(Elems[j], Elems[j+3], Elems[j+6]);
        }

        const TVector3D<T>& operator[](int j) const
        {
            return TVector3D<T>(Elems[j], Elems[j+3], Elems[j+6]);
        }

        T Det()
        {
            return Elems[0] * Elems[4] * Elems[8] +
                Elems[1] * Elems[5] * Elems[6] +
                Elems[2] * Elems[3] * Elems[7] -
                Elems[2] * Elems[4] * Elems[6] -
                Elems[1] * Elems[3] * Elems[8] -
                Elems[0] * Elems[5] * Elems[7];
        }

        Tilc::TVector3D<T> GetRow(int i)
        {
            return {Elems[i*3], Elems[i*3+1], Elems[i*2]};
        }

        void SetRow(int i, const TVector3D<T>& v)
        {
            Elems[i*3] = v.x;
            Elems[i*3 + 1] = v.y;
            Elems[i*3 + 2] = v.z;
        }

        Tilc::TVector3D<T> GetCol(int i)
        {
            return {Elems[i], Elems[3+i], Elems[6+i]};
        }

        void SetCol(int i, const TVector4D<T>& v)
        {
            Elems[i] = v.x;
            Elems[i + 3] = v.y;
            Elems[i + 6] = v.z;
        }
    };

    template <typename T>
    class TMatrix4
    {
    public:
        union
        {
            T Elems[16];
            struct
            {
                // first row
                T e11;
                T e12;
                T e13;
                T e14;

                // second row
                T e21;
                T e22;
                T e23;
                T e24;

                // third row
                T e31;
                T e32;
                T e33;
                T e34;

                // fourth row
                T e41;
                T e42;
                T e43;
                T e44;
            };
        };

        TMatrix4(bool UnitMatrix = false)
        {
            std::memset(&Elems, 0, sizeof(T) * 16);
            if (UnitMatrix)
            {
                e11 = 1;
                e22 = 1;
                e33 = 1;
                e44 = 1;
            }
        };

        TMatrix4(T DiagonalElem)
        {
            std::memset(&Elems, 0, sizeof(T) * 16);
            e11 = DiagonalElem;
            e22 = DiagonalElem;
            e33 = DiagonalElem;
            e44 = DiagonalElem;
        };

        TMatrix4(std::initializer_list<T> List)
        {
            const T* it { List.begin() };
            int i = 0;
            for (int i = 0; i < List.size() && i < 16; ++i, ++it)
            {
                Elems[i] = *it;
            }
        }

        TMatrix4<T>& operator=(const TMatrix4<T>& Mat)
        {
            std::memcpy(&Elems, &Mat.Elems, sizeof(T) * 16);
            return *this;
        }

        bool operator==(const TMatrix4<T> Mat)
        {
            return std::memcmp(&Elems, &Mat.Elems, sizeof(T) * 16) == 0;
        }

        TMatrix4<T> operator+(const TMatrix4<T>& Mat)
        {
            return {
                e11 + Mat.e11, e12 + Mat.e12, e13 + Mat.e13, e14 + Mat.e14,
                e21 + Mat.e21, e22 + Mat.e22, e23 + Mat.e23, e24 + Mat.e24,
                e31 + Mat.e31, e32 + Mat.e32, e33 + Mat.e33, e34 + Mat.e34,
                e41 + Mat.e41, e42 + Mat.e42, e43 + Mat.e43, e44 + Mat.e44,
            };
        }

        TMatrix4<T> operator-(const TMatrix4<T>& Mat)
        {
            return {
                e11 - Mat.e11, e12 - Mat.e12, e13 - Mat.e13, e14 - Mat.e14,
                e21 - Mat.e21, e22 - Mat.e22, e23 - Mat.e23, e24 - Mat.e24,
                e31 - Mat.e31, e32 - Mat.e32, e33 - Mat.e33, e34 - Mat.e34,
                e41 - Mat.e41, e42 - Mat.e42, e43 - Mat.e43, e44 - Mat.e44,
            };
        }

        TMatrix4<T> operator*(float v)
        {
            return {
                e11 * v, e12 * v, e13 * v, e14 * v,
                e21 * v, e22 * v, e23 * v, e24 * v,
                e31 * v, e32 * v, e33 * v, e34 * v,
                e41 * v, e42 * v, e43 * v, e44 * v,
            };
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
            return {
                e11 * Mat.e11 + e12 * Mat.e21 + e13 * Mat.e31 + e14 * Mat.e41,
                e11 * Mat.e12 + e12 * Mat.e22 + e13 * Mat.e32 + e14 * Mat.e42,
                e11 * Mat.e13 + e12 * Mat.e23 + e13 * Mat.e33 + e14 * Mat.e43,
                e11 * Mat.e14 + e12 * Mat.e24 + e13 * Mat.e34 + e14 * Mat.e44,

                e21 * Mat.e11 + e22 * Mat.e21 + e23 * Mat.e31 + e24 * Mat.e41,
                e21 * Mat.e12 + e22 * Mat.e22 + e23 * Mat.e32 + e24 * Mat.e42,
                e21 * Mat.e13 + e22 * Mat.e23 + e23 * Mat.e33 + e24 * Mat.e43,
                e21 * Mat.e14 + e22 * Mat.e24 + e23 * Mat.e34 + e24 * Mat.e44,

                e31 * Mat.e11 + e32 * Mat.e21 + e33 * Mat.e31 + e34 * Mat.e41,
                e31 * Mat.e12 + e32 * Mat.e22 + e33 * Mat.e32 + e34 * Mat.e42,
                e31 * Mat.e13 + e32 * Mat.e23 + e33 * Mat.e33 + e34 * Mat.e43,
                e31 * Mat.e14 + e32 * Mat.e24 + e33 * Mat.e34 + e34 * Mat.e44,

                e41 * Mat.e11 + e42 * Mat.e21 + e43 * Mat.e31 + e44 * Mat.e41,
                e41 * Mat.e12 + e42 * Mat.e22 + e43 * Mat.e32 + e44 * Mat.e42,
                e41 * Mat.e13 + e42 * Mat.e23 + e43 * Mat.e33 + e44 * Mat.e43,
                e41 * Mat.e14 + e42 * Mat.e24 + e43 * Mat.e34 + e44 * Mat.e44
            };
        }

        TMatrix4<T>& operator*=(const TMatrix4<T>& Mat)
        {
            e11 = e11 * Mat.e11 + e12 * Mat.e21 + e13 * Mat.e31 + e14 * Mat.e41;
            e12 = e11 * Mat.e12 + e12 * Mat.e22 + e13 * Mat.e32 + e14 * Mat.e42;
            e13 = e11 * Mat.e13 + e12 * Mat.e23 + e13 * Mat.e33 + e14 * Mat.e43;
            e14 = e11 * Mat.e14 + e12 * Mat.e24 + e13 * Mat.e34 + e14 * Mat.e44;

            e21 = e21 * Mat.e11 + e22 * Mat.e21 + e23 * Mat.e31 + e24 * Mat.e41;
            e22 = e21 * Mat.e12 + e22 * Mat.e22 + e23 * Mat.e32 + e24 * Mat.e42;
            e23 = e21 * Mat.e13 + e22 * Mat.e23 + e23 * Mat.e33 + e24 * Mat.e43;
            e24 = e21 * Mat.e14 + e22 * Mat.e24 + e23 * Mat.e34 + e24 * Mat.e44;

            e31 = e31 * Mat.e11 + e32 * Mat.e21 + e33 * Mat.e31 + e34 * Mat.e41;
            e32 = e31 * Mat.e12 + e32 * Mat.e22 + e33 * Mat.e32 + e34 * Mat.e42;
            e33 = e31 * Mat.e13 + e32 * Mat.e23 + e33 * Mat.e33 + e34 * Mat.e43;
            e34 = e31 * Mat.e14 + e32 * Mat.e24 + e33 * Mat.e34 + e34 * Mat.e44;

            e41 = e41 * Mat.e11 + e42 * Mat.e21 + e43 * Mat.e31 + e44 * Mat.e41;
            e42 = e41 * Mat.e12 + e42 * Mat.e22 + e43 * Mat.e32 + e44 * Mat.e42;
            e43 = e41 * Mat.e13 + e42 * Mat.e23 + e43 * Mat.e33 + e44 * Mat.e43;
            e44 = e41 * Mat.e14 + e42 * Mat.e24 + e43 * Mat.e34 + e44 * Mat.e44;
            return *this;
        }

        float& operator()(int i, int j)
        {
            return Elems[i * 4 + j];
        }

        const float& operator()(int i, int j) const
        {
            return Elems[i * 4 + j];
        }

        TVector4D<T>& operator[](int j)
        {
            return TVector4D<T>(Elems[j], Elems[j+4], Elems[j+8], Elems[j+12]);
        }

        const TVector4D<T>& operator[](int j) const
        {
            return TVector4D<T>(Elems[j], Elems[j+4], Elems[j+8], Elems[j+12]);
        }

        TMatrix3<T> ToMat3()
        {
            return {
                this->e11, this->e12, this->e13,
                this->e21, this->e22, this->e23,
                this->e31, this->e32, this->e33
            };
        }

        T Det()
        {
            return Elems[0] * Elems[4] * Elems[8] +
                Elems[1] * Elems[5] * Elems[6] +
                Elems[2] * Elems[3] * Elems[7] -
                Elems[2] * Elems[4] * Elems[6] -
                Elems[1] * Elems[3] * Elems[8] -
                Elems[0] * Elems[5] * Elems[7];
        }

        TVector4D<T> GetCol(int i) const
        {
            return TVector4D<T>(Elems[i], Elems[i+4], Elems[i+8], Elems[i+12]);
        }

        void SetCol(int i, const TVector4D<T>& v)
        {
            Elems[i] = v.x;
            Elems[i + 4] = v.y;
            Elems[i + 8] = v.z;
            Elems[i + 12] = v.w;
        }

        TVector4D<T> GetRow(int i) const
        {
            return TVector4D<T>(Elems[i*4], Elems[i*4+1], Elems[i*4+2], Elems[i*4+3]);
        }

        void SetRow(int i, const TVector4D<T>& v)
        {
            Elems[i*4] = v.x;
            Elems[i*4 + 1] = v.y;
            Elems[i*4 + 2] = v.z;
            Elems[i*4 + 3] = v.w;
        }
    };

    template <typename T>
    std::ostream& operator <<(std::ostream& Stream, TMatrix3<T> v)
    {
        Stream  << std::setw(10) << std::setprecision(4) << v.Elems[0]
                << std::setw(10) << std::setprecision(4) << v.Elems[1]
                << std::setw(10) << std::setprecision(4) << v.Elems[2] << std::endl;

        Stream  << std::setw(10) << std::setprecision(4) << v.Elems[3]
                << std::setw(10) << std::setprecision(4) << v.Elems[4]
                << std::setw(10) << std::setprecision(4) << v.Elems[5] << std::endl;

        Stream  << std::setw(10) << std::setprecision(4) << v.Elems[6]
                << std::setw(10) << std::setprecision(4) << v.Elems[7]
                << std::setw(10) << std::setprecision(4) << v.Elems[8] << std::endl;

        return Stream;
    }

    template <typename T>
    std::ostream& operator <<(std::ostream& Stream, TMatrix4<T> v)
    {
        Stream  << std::setw(10) << std::setprecision(4) << v.Elems[0]
                << std::setw(10) << std::setprecision(4) << v.Elems[1]
                << std::setw(10) << std::setprecision(4) << v.Elems[2]
                << std::setw(10) << std::setprecision(4) << v.Elems[3] << std::endl;

        Stream  << std::setw(10) << std::setprecision(4) << v.Elems[4]
                << std::setw(10) << std::setprecision(4) << v.Elems[5]
                << std::setw(10) << std::setprecision(4) << v.Elems[6]
                << std::setw(10) << std::setprecision(4) << v.Elems[7] << std::endl;

        Stream  << std::setw(10) << std::setprecision(4) << v.Elems[8]
                << std::setw(10) << std::setprecision(4) << v.Elems[9]
                << std::setw(10) << std::setprecision(4) << v.Elems[10]
                << std::setw(10) << std::setprecision(4) << v.Elems[11] << std::endl;

        Stream  << std::setw(10) << std::setprecision(4) << v.Elems[12]
                << std::setw(10) << std::setprecision(4) << v.Elems[13]
                << std::setw(10) << std::setprecision(4) << v.Elems[14]
                << std::setw(10) << std::setprecision(4) << v.Elems[15] << std::endl;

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
