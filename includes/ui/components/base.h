#pragma once
#include "geometry.h"
#include "vector.h"
#include <stdint.h>
#include <stdbool.h>

typedef struct Component Component;
typedef struct VTableComponent VTableComponent;
typedef enum ActionResult ActionResult;
typedef enum StateComponent StateComponent;
typedef enum ComponentType ComponentType;
typedef struct EventCallbackParam EventCallbackParam;
typedef struct Renderer Renderer;
typedef struct CompContext CompContext;
typedef struct WindowContext WindowContext;
typedef Vec(Component*) Vec_CompPtr;

enum ActionResult {
    ACT_RESULT_NOTHING = 0,
    ACT_RESULT_REDRAW = 1 << 0,
    ACT_RESULT_TRACK_MOUSE_START = 1 << 1,
    ACT_RESULT_TRACK_MOUSE_STOP = 1 << 2,
    ACT_RESULT_PLAY_SONG_BEEP = 1 << 3,
    ACT_RESULT_WIN_HIDE = 1 << 4,
};

enum ComponentType {
    COMP_TYPE_LABEL,
    COMP_TYPE_BUTTON,
    COMP_TYPE_PROGRESS_BAR,
    COMP_TYPE_LISTVIEW,
    COMP_TYPE_THUMBNAIL
};

enum StateComponent {
    COMP_STATE_IDLE = 0,
    COMP_STATE_HOVER = 1,
    COMP_STATE_PRESS = 2
};

struct Component {
    VTableComponent* vtbl;
    ComponentType type;
    StateComponent state;
    RectF bounds;
};

struct CompContext {
    WindowContext* win_ctx;
    union {
        PointF mouse;
        uint64_t key;
        float wheel;
    };
};

struct VTableComponent {
    ActionResult(*on_click_down)(Component* self, CompContext* ctx);
    ActionResult(*on_click_up)(Component* self, CompContext* ctx);
    ActionResult(*on_dbl_click)(Component* self, CompContext* ctx);
    ActionResult(*on_mouse_move)(Component* self, CompContext* ctx);
    ActionResult(*on_mouse_in)(Component* self, CompContext* ctx);
    ActionResult(*on_mouse_out)(Component* self, CompContext* ctx);
    ActionResult(*on_mouse_wheel)(Component* self, CompContext* ctx);
    ActionResult(*on_key_down)(Component* self, CompContext* ctx);
    void(*on_paint)(Component* self, Renderer* renderer);
};

#ifdef _WIN32
#include <windows.h>
#define KEYCODE_UP        VK_UP
#define KEYCODE_DOWN      VK_DOWN
#define KEYCODE_BACK      VK_BACK
#define KEYCODE_RETURN    VK_RETURN
#endif

ActionResult comp_mouse_move(Component* comp, CompContext* ctx);
ActionResult comp_mouse_down_left(Component* comp, CompContext* ctx);
ActionResult comp_mouse_up_left(Component* comp, CompContext* ctx);
ActionResult comp_key_down(Component* comp, CompContext* ctx);
ActionResult comp_dbl_click(Component* comp, CompContext* ctx);
ActionResult comp_mouse_wheel(Component* comp, CompContext* ctx);
void comp_paint(Component* comp, Renderer* renderer);