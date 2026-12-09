#pragma once
#include "components/base.h"
#include "window/defs.h"

typedef struct Button Button;
typedef void (*ButtonEvent) (Component* sender, WindowContext* context);
struct Button
{
    Component b;
    const wchar_t* text;
    ButtonEvent on_click;
};

Button btn_create(const wchar_t* name, ButtonEvent event);