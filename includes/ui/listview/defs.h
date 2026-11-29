#pragma once
#include "vector.h"
#include "geometry.h"
#include "renderer.h"

typedef Vec(void*) PtrVec;
typedef int (*CallbackSort) (const void*, const void*, bool isAscending);

#define ROW_HEIGHT              26.0f
#define ROW_GAP                  2.0f
#define ICON_SIZE               16.0f
#define ARROW_WIDTH             10.0f
#define ARROW_HEIGHT             6.0f
#define ARROW_MARGE_RIGHT       10.0f
#define COL_HEADER_HEIGHT       34.0f
#define SCROLLBAR_WIDTH         14.0f
#define MIN_THUMB_HEIGHT        20.0f

#define CLAMP(val, vmin, vmax) ( ((val) < (vmin)) ? (vmin) : (((val) > (vmax)) ? (vmax) : (val)) )

typedef struct {
    wchar_t* text;
    unsigned* idx_text_column;
    size_t text_len;
} LV_Row_Base;

typedef Vec(LV_Row_Base) LV_Row_Vec;

typedef struct {
    RectF padding;
    const wchar_t* name;
    float width;
    float widthPercent;
    CallbackSort FuncComparison;
} LV_Column;

typedef struct {
    LV_Row_Base* ptr;
    unsigned size_item;
    unsigned count;
    int idx_hover;
    int idx_select;
} LV_Rows;

typedef struct {
    LV_Column* ptr;
    unsigned count;
    int idx_hover;
    int idx_sort;
} LV_Columns;

typedef struct {
    RectF bounds;
    RectF itemsArea;
    RectF sbTrack;
    RectF headRect;

    LV_Columns columns;
    LV_Rows rows;

    PtrVec sortedRows;

    bool isDraggingScroll;
    bool enableScroll;
    bool ascendingSort;

    float scrollPos;
    float maxScrollPos;
    float dragYOffset;
    float sbThumbHeight;
    float maxThumbY;

    void (*on_dbl_click_item) (void* self, int i); 
    void (*on_draw_item) (Renderer* r, LV_Columns* cols, void* row, RectF* bounds);
} ListView;

typedef enum {
    ACT_RESULT_NOTHING = 0,
    ACT_RESULT_REDRAW = 1 << 0,
    ACT_RESULT_TRACK_MOUSE_START = 1 << 1,
    ACT_RESULT_TRACK_MOUSE_STOP = 1 << 2,
    ACT_RESULT_PLAY_SONG_BEEP = 1 << 3,
} ActionResult;

typedef struct {
    int start;
    int end;
} IndexRange;


#ifdef _WIN32
#include <windows.h>
#define KEYCODE_UP        VK_UP
#define KEYCODE_DOWN      VK_DOWN
#define KEYCODE_BACK      VK_BACK
#define KEYCODE_RETURN    VK_RETURN
#endif