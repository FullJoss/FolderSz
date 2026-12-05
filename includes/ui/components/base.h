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
typedef Vec(Component*) Vec_CompPtr;
typedef struct Renderer Renderer;

enum ActionResult {
    ACT_RESULT_NOTHING = 0,
    ACT_RESULT_REDRAW = 1 << 0,
    ACT_RESULT_TRACK_MOUSE_START = 1 << 1,
    ACT_RESULT_TRACK_MOUSE_STOP = 1 << 2,
    ACT_RESULT_PLAY_SONG_BEEP = 1 << 3,
};

enum ComponentType {
    COMP_TYPE_BUTTON,
    COMP_TYPE_PROGRESS_BAR,
    COMP_TYPE_LISTVIEW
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

struct EventCallbackParam {
    Vec_CompPtr* vec_ui;
    void* user_data;
};

struct VTableComponent {
    ActionResult(*on_click_down)(Component* self);
    ActionResult(*on_click_up)(Component* self);
    ActionResult(*on_dbl_click)(Component* self, PointF mouse);
    ActionResult(*on_mouse_move)(Component* self, PointF mouse);
    ActionResult(*on_mouse_wheel)(Component* self, float wheel);
    ActionResult(*on_key_down)(Component* self, uint64_t key);
    void(*on_paint)(Component* self, Renderer* renderer);
};

#ifdef _WIN32
#include <windows.h>
#define KEYCODE_UP        VK_UP
#define KEYCODE_DOWN      VK_DOWN
#define KEYCODE_BACK      VK_BACK
#define KEYCODE_RETURN    VK_RETURN
#endif

ActionResult comp_mouse_move(Component* comp, PointF mouse);
ActionResult comp_mouse_down_left(Component* comp, PointF mouse);
ActionResult comp_mouse_up_left(Component* comp, PointF mouse);
ActionResult comp_key_down(Component* comp, uint64_t key);
ActionResult comp_dbl_click(Component* comp, PointF mouse);
ActionResult comp_mouse_wheel(Component* comp, float wheel);
void comp_paint(Component* comp, Renderer* renderer);