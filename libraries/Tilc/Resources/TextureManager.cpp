#include "Tilc/configure.h"
#include "SDL3_image/SDL_image.h"
#include "Tilc/Game.h"
#include "Tilc/Resources/TextureManager.h"
#include "Tilc/Data/DataDbResources.h"
#include "Tilc/Utils/ExtString.h"
#include "Tilc/Graphics/GraphicsUtils.h"
#ifdef max
    #undef max
    #undef min
#endif
#include <algorithm>

Tilc::Resources::TResourceTexture::~TResourceTexture()
{
    if (m_Resource)
    {
        switch (m_TextureType)
        {
        case ETextureType::SDL_Surface:
            SDL_DestroySurface(static_cast<SDL_Surface*>(m_Resource));
            m_Resource = nullptr;
            break;
        case ETextureType::SDL_Texture:
            SDL_DestroyTexture(static_cast<SDL_Texture*>(m_Resource));
            m_Resource = nullptr;
            break;
        default:
            break;
        }
    }
}

SDL_Surface* Tilc::Resources::TTextureManager::LoadResourceToSurface(const TResourceInfo& ResourceInfo, bool ForceAddAlpha)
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

Tilc::Resources::TResourceTexture* Tilc::Resources::TTextureManager::Load(const TResourceInfo& ResourceInfo, bool ForceAddAlpha)
{
    void* ResourcePointer = nullptr;
    int TexWidth = 0;
    int TexHeight = 0;
    int NumberOfChannels = 0;
    SDL_PixelFormat Format = (SDL_PixelFormat)0;
    SDL_Surface* Surface = nullptr;
    SDL_Texture* Texture = nullptr;
    GLuint GLTex = 0;
    Tilc::Resources::ETextureType TextureType = Tilc::Resources::ETextureType::None;
    Surface = LoadResourceToSurface(ResourceInfo, ForceAddAlpha);

    if (Surface)
    {
        TexWidth = Surface->w;
        TexHeight = Surface->h;
        NumberOfChannels = 0;
        Format = Surface->format;

        if (ResourceInfo.m_Type == "SDL_Surface" || ResourceInfo.m_Type == "SDL_Texture")
        {
            if (ResourceInfo.m_Type == "SDL_Surface")
            {
                TextureType = Tilc::Resources::ETextureType::SDL_Surface;
                ResourcePointer = Surface;
            }
            else if (ResourceInfo.m_Type == "SDL_Texture")
            {
                TextureType = Tilc::Resources::ETextureType::SDL_Texture;
                Texture = SDL_CreateTextureFromSurface(Tilc::GameObject->m_Window->GetRenderer(), Surface);
                //SDL_SetTextureBlendMode(Texture, SDL_BLENDMODE_BLEND);
                SDL_DestroySurface(Surface);
                Surface = nullptr;
                if (!Texture)
                {
                    SDL_Log("Couldn't create static texture: %s", SDL_GetError());
                    return nullptr;
                }
                ResourcePointer = Texture;
            }
        }
    }

    TResourceTexture* Resource = new (std::nothrow) TResourceTexture(ResourcePointer);
    if (!Resource)
    {
        if (Surface)
        {
            SDL_DestroySurface(Surface);
            Surface = nullptr;
        }
        if (Texture)
        {
            SDL_DestroyTexture(Texture);
            Texture = nullptr;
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

    return Resource;
}

Tilc::Resources::TResourceTexture* Tilc::Resources::TTextureManager::LoadFromFile(const Tilc::TExtString& FileName, const Tilc::TExtString& ResourceType, TResourceInfo& ResourceInfo, bool ForceAddAlpha, int RasterizationWidth, int RasterizationHeight)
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

Tilc::Resources::TResourceTexture* Tilc::Resources::TTextureManager::LoadFromMemory(const unsigned char* data, int size, const Tilc::TExtString& ResourceType, bool ForceAddAlpha)
{
    Tilc::Resources::TResourceTexture* Resource{};
    SDL_Texture* Texture{};

    SDL_Surface* Surface = Tilc::Graphics::LoadSurfaceFromMemory(data, size, ForceAddAlpha);
    if (Surface && ForceAddAlpha)
    {
        // Konwersja wymuszająca format RGBA32
        SDL_Surface* rgbaSurface = SDL_ConvertSurface(Surface, SDL_PIXELFORMAT_RGBA32);
        SDL_DestroySurface(Surface);
        Surface = rgbaSurface;
    }

    if (Surface && ResourceType == "SDL_Texture")
    {
        SDL_Renderer* Renderer = Tilc::GameObject->m_Window->GetRenderer();
        Texture = SDL_CreateTextureFromSurface(Renderer, Surface);
        SDL_DestroySurface(Surface);
        Surface = nullptr;
        if (!Texture)
        {
            std::cerr << "Błąd IMG_LoadTexture_IO: " << SDL_GetError() << std::endl;
            return nullptr;
        }
        Resource = new (std::nothrow) TResourceTexture(Texture);
        if (!Resource)
        {
            SDL_DestroyTexture(Texture);
            Texture = nullptr;
            return nullptr;
        }
        Resource->m_TextureType = ETextureType::SDL_Texture;
        Resource->m_TexWidth = Texture->w;
        Resource->m_TexHeight = Texture->h;
        Resource->m_Format = Texture->format;
    }
    else if (Surface && ResourceType == "SDL_Surface")
    {
        Resource = new (std::nothrow) TResourceTexture(Surface);
        if (!Resource)
        {
            SDL_DestroySurface(Surface);
            Surface = nullptr;
            return nullptr;
        }
        Resource->m_TextureType = ETextureType::SDL_Surface;
        Resource->m_TexWidth = Surface->w;
        Resource->m_TexHeight = Surface->h;
        Resource->m_Format = Surface->format;
    }

    return Resource;
}

Tilc::Resources::TResourceTexture* Tilc::Resources::TTextureManager::AddResourceFromTexture(const Tilc::TExtString& Id, SDL_Texture* Texture)
{
    TResourceTexture* Resource = new (std::nothrow) TResourceTexture(Texture);
    if (!Resource)
    {
        return nullptr;
    }
    Resource->m_TextureType = ETextureType::SDL_Texture;
    Resource->m_TexWidth = Texture->w;
    Resource->m_TexHeight = Texture->h;
    Resource->m_Format = Texture->format;
    if (AddResource(Id, Resource))
    {
        return Resource;
    }
    delete Resource;
    return nullptr;
}
