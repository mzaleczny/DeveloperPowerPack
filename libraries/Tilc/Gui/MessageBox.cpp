#include "Tilc/Gui/MessageBox.h"
#include "SDL3/SDL.h"
#include "Tilc/Game.h"

DECLSPEC int Tilc::Gui::MessageBox(const Tilc::TExtString& caption, const Tilc::TExtString& message)
{
    SDL_ShowSimpleMessageBox(
        SDL_MESSAGEBOX_INFORMATION,
        caption.c_str(),
        message.c_str(),
        Tilc::GameObject->m_Window->GetRenderWindow()
    );
    SDL_Log("%s", message.c_str());
    int result = 0;
    return result;
}

DECLSPEC int Tilc::Gui::AlertBox(const Tilc::TExtString& message)
{
    SDL_ShowSimpleMessageBox(
        SDL_MESSAGEBOX_WARNING,
        "Uwaga",
        message.c_str(),
        Tilc::GameObject->m_Window->GetRenderWindow()
    );
    SDL_Log("Uwaga: %s", message.c_str());
    int result = 0;
    return result;
}

DECLSPEC int Tilc::Gui::WarningBox(const Tilc::TExtString& message)
{
    SDL_ShowSimpleMessageBox(
        SDL_MESSAGEBOX_WARNING,
        "Uwaga",
        message.c_str(),
        Tilc::GameObject->m_Window->GetRenderWindow()
    );
    SDL_Log("Uwaga: %s", message.c_str());
    int result = 0;
    return result;
}

DECLSPEC int Tilc::Gui::QuestionBox(const Tilc::TExtString& message)
{
    SDL_MessageBoxButtonData buttons[] = {
        {
            .flags = SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT,
            .buttonID = 1,
            .text = "Tak"
        },
        {
            .flags = SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT,
            .buttonID = 0,
            .text = "Nie"
        }
    };

    SDL_MessageBoxData messageboxdata = {
        .flags = SDL_MESSAGEBOX_INFORMATION,
        .window = Tilc::GameObject->m_Window->GetRenderWindow(),
        .title = "Potwierdzenie",
        .message = message.c_str(),
        .numbuttons = SDL_arraysize(buttons),
        .buttons = buttons,
        .colorScheme = NULL
    };

    int result = -1;
    if (!SDL_ShowMessageBox(&messageboxdata, &result)) {
        SDL_Log("Błąd wyświetlania okna: %s\n", SDL_GetError());
        return 1;
    }
    return result;
}

DECLSPEC int Tilc::Gui::QuestionCancelBox(const Tilc::TExtString& message)
{
    SDL_MessageBoxButtonData buttons[] = {
        {
            .flags = SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT,
            .buttonID = 1,
            .text = "Tak"
        },
        {
            .flags = SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT,
            .buttonID = 0,
            .text = "Nie"
        },
        {
            .flags = SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT,
            .buttonID = 2,
            .text = "Anuluj"
        }
    };

    SDL_MessageBoxData messageboxdata = {
        .flags = SDL_MESSAGEBOX_INFORMATION,
        .window = Tilc::GameObject->m_Window->GetRenderWindow(),
        .title = "Potwierdzenie",
        .message = message.c_str(),
        .numbuttons = SDL_arraysize(buttons),
        .buttons = buttons,
        .colorScheme = NULL
    };

    int result = -1;
    if (!SDL_ShowMessageBox(&messageboxdata, &result)) {
        SDL_Log("Błąd wyświetlania okna: %s\n", SDL_GetError());
        return 1;
    }
    return result;
}

DECLSPEC int Tilc::Gui::ErrorBox(const Tilc::TExtString& message)
{
    SDL_ShowSimpleMessageBox(
        SDL_MESSAGEBOX_ERROR,
        "Błąd",
        message.c_str(),
        Tilc::GameObject->m_Window->GetRenderWindow()
    );
    SDL_Log("Błąd: %s", message.c_str());
    int result = 0;
    return result;
}

DECLSPEC int Tilc::Gui::InformationBox(const Tilc::TExtString& message)
{
    SDL_ShowSimpleMessageBox(
        SDL_MESSAGEBOX_INFORMATION,
        "Informacja",
        message.c_str(),
        Tilc::GameObject->m_Window->GetRenderWindow()
    );
    SDL_Log("Informacja: %s", message.c_str());
    int result = 0;
    return result;
}

DECLSPEC bool Tilc::Gui::IsMessageBoxOpened()
{
    return false;
}

DECLSPEC void Tilc::Gui::ShowSystemError(const Tilc::TExtString PrependString)
{
	ErrorBox(PrependString + SDL_GetError());
}
