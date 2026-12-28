#include "Tilc/configure.h"
#include "SDL3_image/SDL_image.h"
#include "Tilc/Game.h"
#include "Tilc/Game3D/Resources/TextureManager.h"
#include "Tilc/Data/DataDbResources.h"
#include "Tilc/Utils/ExtString.h"
#include "Tilc/Graphics/GraphicsUtils.h"
#ifdef max
    #undef max
    #undef min
#endif
#include <algorithm>

Tilc::Game3D::Resources::TResourceTexture3D::~TResourceTexture3D()
{
    if (m_Resource)
    {
        if (m_TextureType == Tilc::Resources::ETextureType::GL_Texture)
        {
            glDeleteTextures(1, reinterpret_cast<GLuint*>(&m_Resource));
            m_Resource = nullptr;
        }
    }
}

Tilc::Game3D::Resources::TResourceTexture3D* Tilc::Game3D::Resources::TTextureManager::Load(const Tilc::Resources::TResourceInfo& ResourceInfo, bool ForceAddAlpha)
{
    SDL_Surface* Surface = LoadResourceToSurface(ResourceInfo, ForceAddAlpha);
    if (!Surface) return nullptr;

    auto* Resource = CreateGLTextureResourceFromSDLSurface(Surface);
    SDL_DestroySurface(Surface);

    return Resource;
}

Tilc::Game3D::Resources::TResourceTexture3D* Tilc::Game3D::Resources::TTextureManager::LoadFromFile(const Tilc::TExtString& FileName, const Tilc::TExtString& ResourceType, Tilc::Resources::TResourceInfo& ResourceInfo, bool ForceAddAlpha, int RasterizationWidth, int RasterizationHeight)
{
    ResourceInfo.m_SlotNumber = -1;
    ResourceInfo.m_Source = FileName;
    ResourceInfo.m_SourceName = "";
    ResourceInfo.m_SourceType = "File";
    ResourceInfo.m_Type = ResourceType;
    ResourceInfo.m_Width = RasterizationWidth;
    ResourceInfo.m_Height = RasterizationHeight;
    return Load(ResourceInfo, ForceAddAlpha);
}

Tilc::Game3D::Resources::TResourceTexture3D* Tilc::Game3D::Resources::TTextureManager::LoadFromMemory(const unsigned char* data, int size, const Tilc::TExtString& ResourceType, bool ForceAddAlpha)
{
    Tilc::Game3D::Resources::TResourceTexture3D* Resource{};
    SDL_Surface* Surface = Tilc::Graphics::LoadSurfaceFromMemory(data, size, ForceAddAlpha);

    if (Surface)
    {
        Resource = CreateGLTextureResourceFromSDLSurface(Surface);
        SDL_DestroySurface(Surface);
    }

    return Resource;
}

Tilc::Game3D::Resources::TResourceTexture3D* Tilc::Game3D::Resources::TTextureManager::CreateGLTextureResourceFromSDLSurface(SDL_Surface* Surface)
{
    void* ResourcePointer = nullptr;
    int TexWidth = 0;
    int TexHeight = 0;
    int NumberOfChannels = 0;
    SDL_PixelFormat Format = (SDL_PixelFormat)0;
    SDL_Texture* Texture = nullptr;
    GLuint GLTex = 0;
    Tilc::Resources::ETextureType TextureType = Tilc::Resources::ETextureType::GL_Texture;
    Tilc::Game3D::Resources::TResourceTexture3D* Resource = nullptr;

    if (Surface)
    {
        TexWidth = Surface->w;
        TexHeight = Surface->h;
        NumberOfChannels = 0;
        Format = Surface->format;

#if FORCE_OPENGL_ES != 1
        glCreateTextures(GL_TEXTURE_2D, 1, &GLTex);
        glTextureParameteri(GLTex, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTextureParameteri(GLTex, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTextureParameteri(GLTex, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTextureParameteri(GLTex, GL_TEXTURE_WRAP_T, GL_REPEAT);
        GLenum GLInternalFormat = 0;
        GLenum GLFormat = 0;
        switch (Format)
        {
        case SDL_PIXELFORMAT_ABGR32:
            GLInternalFormat = GL_ABGR_EXT;
            GLFormat = GL_ABGR_EXT;
            break;
        case SDL_PIXELFORMAT_BGR24:
            GLInternalFormat = GL_BGR;
            GLFormat = GL_BGR;
            break;
        case SDL_PIXELFORMAT_RGBA32:
            GLInternalFormat = GL_RGBA8;
            GLFormat = GL_RGBA;
            break;
        case SDL_PIXELFORMAT_RGB24:
            GLInternalFormat = GL_RGB8;
            GLFormat = GL_RGB;
            break;
        default:
            break;
        }
        // Second parameter in function belows specifies number of mipmaps (Levels of Detail) to generate
        glTextureStorage2D(GLTex, std::floor(std::log2(std::max(TexWidth, TexHeight))), GLInternalFormat, TexWidth, TexHeight);
        glTextureSubImage2D(GLTex, 0, 0, 0, TexWidth, TexHeight, GLFormat, GL_UNSIGNED_BYTE, Surface->pixels);
        glGenerateTextureMipmap(GLTex);

#else
        // 1. Tworzenie tekstury
        glGenTextures(1, &GLTex);
        glBindTexture(GL_TEXTURE_2D, GLTex);

        // 2. Parametry tekstury
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        // UWAGA: GL_CLAMP_TO_BORDER NIE ISTNIEJE w GLES3
        // UWAGA: GL_TEXTURE_BORDER_COLOR NIE ISTNIEJE w GLES3

        // 3. Format wewnętrzny i format danych
        GLenum GLInternalFormat = 0;
        GLenum GLFormat = 0;

        switch (Format)
        {
        case SDL_PIXELFORMAT_ABGR32:
            GLInternalFormat = GL_RGBA8;   // GLES3 NIE MA GL_ABGR_EXT
            GLFormat = GL_RGBA;
            break;

        case SDL_PIXELFORMAT_BGR24:
            GLInternalFormat = GL_RGB8;
            GLFormat = GL_RGB;             // GLES3 NIE MA GL_BGR
            break;

        case SDL_PIXELFORMAT_RGBA32:
            GLInternalFormat = GL_RGBA8;
            GLFormat = GL_RGBA;
            break;

        case SDL_PIXELFORMAT_RGB24:
            GLInternalFormat = GL_RGB8;
            GLFormat = GL_RGB;
            break;
        default:
            break;
        }

        // 4. Wczytanie danych tekstury
        glTexImage2D(GL_TEXTURE_2D, 0, GLInternalFormat, TexWidth, TexHeight, 0, GLFormat, GL_UNSIGNED_BYTE, Surface->pixels);

        // 5. Generowanie mipmap
        glGenerateMipmap(GL_TEXTURE_2D);

        // 6. Odwiązanie (opcjonalne)
        glBindTexture(GL_TEXTURE_2D, 0);
#endif

        ResourcePointer = reinterpret_cast<void*>(static_cast<int64_t>(GLTex));
        TextureType = Tilc::Resources::ETextureType::GL_Texture;
        Resource = new (std::nothrow) Tilc::Game3D::Resources::TResourceTexture3D(ResourcePointer);
        if (!Resource)
        {
            if (GLTex)
            {
                glDeleteTextures(1, &GLTex);
                GLTex = 0;
            }
            return nullptr;
        }
        else
        {
            Resource->m_TextureType = TextureType;
            Resource->m_TexWidth = TexWidth;
            Resource->m_TexHeight = TexHeight;
            Resource->m_Format = Format;
        }
    }
    return Resource;
}

SDL_Surface* Tilc::Game3D::Resources::TTextureManager::LoadResourceToSurface(const Tilc::Resources::TResourceInfo& ResourceInfo, bool ForceAddAlpha)
{
    SDL_PixelFormat Format = (SDL_PixelFormat)0;
    SDL_Surface* Surface = nullptr;

    if (ResourceInfo.m_SourceType == "File")
    {
        if (ResourceInfo.m_Source.ends_with(".svg"))
        {
            SDL_IOStream* stream = SDL_IOFromFile(ResourceInfo.m_Source.c_str(), "r");
            Surface = IMG_LoadSizedSVG_IO(stream, ResourceInfo.m_Width, ResourceInfo.m_Height);
            SDL_CloseIO(stream);
        }
        else
        {
            Surface = IMG_Load(ResourceInfo.m_Source.c_str());
        }
        if (!Surface)
        {
            SDL_Log("ERROR! Couldn't load image: %s", SDL_GetError());
            return nullptr;
        }
        if (Surface && ForceAddAlpha)
        {
            // Konwersja wymuszająca format RGBA32
            SDL_Surface* rgbaSurface = SDL_ConvertSurface(Surface, SDL_PIXELFORMAT_RGBA32);
            if (rgbaSurface)
            {
                SDL_DestroySurface(Surface);
                Surface = rgbaSurface;
            }
        }
    }
    else
    {
        char* Buffer = nullptr;
        size_t BufferSize;
        Tilc::TExtString ResOrigPath;
        //SDL_Texture* Texture = nullptr;

        // Load Backgrounds from the disk
        Tilc::Data::Data->GetResourceByName(ResourceInfo.m_Source.c_str(), ResourceInfo.m_SourceName.c_str(), ResOrigPath, &Buffer, &BufferSize, ResourceInfo.m_SlotNumber);
        if (Buffer)
        {
            // Load Backgrounds from resource file
            Surface = IMG_Load_IO(SDL_IOFromConstMem(Buffer, BufferSize), true);
            //Texture = IMG_LoadTexture_IO(Tilc::GameObject->m_Window->GetRenderer(), SDL_IOFromConstMem(Buffer, BufferSize), true);
            delete[] Buffer;
            Buffer = nullptr;
            if (!Surface)
            {
                SDL_Log("ERROR! Couldn't load image: %s", SDL_GetError());
                return nullptr;
            }
        }
    }

    return Surface;
}
