#pragma once

#include "Tilc/DllGlobals.h"
#include "Tilc/Utils/ExtString.h"

namespace Tilc
{
    namespace Gui {

        DECLSPEC int MessageBox(const Tilc::TExtString& caption, const Tilc::TExtString& message);
        DECLSPEC int AlertBox(const Tilc::TExtString& message);
        DECLSPEC int WarningBox(const Tilc::TExtString& message);
        DECLSPEC int QuestionBox(const Tilc::TExtString& message);
        DECLSPEC int QuestionCancelBox(const Tilc::TExtString& message);
        DECLSPEC int ErrorBox(const Tilc::TExtString& message);
        DECLSPEC int InformationBox(const Tilc::TExtString& message);
        DECLSPEC bool IsMessageBoxOpened();

        DECLSPEC void ShowSystemError(const Tilc::TExtString PrependString = "");

    }
}
