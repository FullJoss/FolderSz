#pragma once
#include "vector.h"
#include "geometry.h"
#include "renderer.h"
#include "components/base.h"

typedef int (*CallbackSort) (const void* A, const void* B, bool isAscending);
typedef struct LV_Row_Base LV_Row_Base;
typedef struct LV_Column LV_Column;
typedef struct LV_Rows LV_Rows;
typedef struct LV_Columns LV_Columns;
typedef struct ListView ListView;
typedef struct IndexRange IndexRange;
typedef Vec(void*) Vec_Ptr;
typedef Vec(LV_Row_Base) Vec_LV_Row;
typedef void (*CallbackDrawLVItem) (Renderer* r, LV_Columns* cols, void* row, RectF* bounds);
typedef struct Window Window;

#define ROW_HEIGHT              26.0f
#define ROW_GAP                  2.0f
#define ICON_SIZE               16.0f
#define ARROW_WIDTH             10.0f
#define ARROW_HEIGHT             6.0f
#define ARROW_MARGE_RIGHT       10.0f
#define COL_HEADER_HEIGHT       30.0f
#define SCROLLBAR_WIDTH          9.0f
#define MIN_THUMB_HEIGHT        20.0f

#define CLAMP(val, vmin, vmax) ( ((val) < (vmin)) ? (vmin) : (((val) > (vmax)) ? (vmax) : (val)) )

struct LV_Row_Base {
    wchar_t* text;
    unsigned* idx_text_column;
    size_t text_len;
};

struct LV_Column {
    RectF padding;
    const wchar_t* name;
    float width;
    float widthPercent;
    CallbackSort FuncComparison;
};

struct LV_Rows {
    LV_Row_Base* ptr;
    unsigned size_item;
    unsigned count;
    int idx_hover;
    int idx_select;
};

struct LV_Columns {
    LV_Column* ptr;
    unsigned count;
    int idx_hover;
    int idx_sort;
};

struct ListView {
    Component b;

    RectF itemsArea;
    RectF sbTrack;
    RectF headRect;

    LV_Columns columns;
    LV_Rows rows;

    Vec_Ptr sortedRows;

    bool isDraggingScroll;
    bool enableScroll;
    bool ascendingSort;

    float scrollPos;
    float maxScrollPos;
    float dragYOffset;
    float sbThumbHeight;
    float maxThumbY;

    void (*on_dbl_click_item) (ListView* self, WindowContext* ctx); 
    CallbackDrawLVItem on_draw_item;
};

struct IndexRange {
    int start;
    int end;
};