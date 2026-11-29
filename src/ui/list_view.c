/*
 * FolderSz - Folder Size Utility
 * Copyright (c) 2026 Joss HR
 * Licensed under the MIT License.
 * See LICENSE file in the project root for details.
 */


#include "list_view.h"
#include "renderer.h"
#include "feature.h"
#include "theme.h"
#include "dialog.h"
#include "backend.h"
#include "dpi.h"

#define CLAMP(val, vmin, vmax) ( ((val) < (vmin)) ? (vmin) : (((val) > (vmax)) ? (vmax) : (val)) )
#define ROW_GAP             2
#define ICON_PADDING        6
#define TEXT_PADDING        10
#define MIN_THUMB_HEIGHT    20

typedef struct {
    int start;
    int end;
} IndexRange;

static wchar_t sizeBuffer[32];
static int ROW_HEIGHT = 26;
static int ICON_SIZE = 16;
static int ARROW_WIDTH = 10;
static int ARROW_HEIGHT = 6;
static int ARROW_MARGE_RIGHT = 10;
static int COL_HEADER_HEIGHT = 34;
static int SCROLLBAR_WIDTH = 14;

static void SelectRowWithKey(HWND hwnd, WPARAM wParam, ListFileView* lfv);
static void FindRowWithKey(HWND hwnd, wchar_t key, ListFileView* lfv);
static void SelectItem(HWND hWnd, ListFileView* lfv, int y);
static inline void DrawHeaderTitle(HDC hdc, ColumnListView* col, int nb_col, RECT bounds, int indexHover, int indexSort, BOOL isAscending);
static inline void DrawScrollBar(HDC hdc, ListFileView* __restrict lfv, int viewHeight, int totalContentHeight);
static inline void DrawItem(Renderer* r, void* __restrict row, RECT rowBounds, RECT itemsArea, ColumnListView* col, int n_col);
static inline void DrawColumnImageList(HDC hdc, int indexIcon, int paddingLeft, RECT rowBounds, RECT itemsArea);
static inline void DrawColumnText(HDC hdc, const wchar_t* __restrict text, RECT textBounds);
static inline RectF GetNextRowBounds(int i, int scrollPos, const RectF area);
static inline RECT GetNextTextBounds(int x, int row, RECT rowBounds, RECT itemsArea);
static inline int GetHoverIndex(HWND hWnd, int ymouse, ListFileView* lfv);
static inline void MoveHorizontalRect(RECT* renderer, const RECT limit, int width, int value);
static inline void InvalidatePairItem(HWND hwnd, RECT bounds, int scrollPos, int i1, int i2);
static inline IndexRange GetIndexRange(ListFileView* __restrict lfv, RECT rcPaint);
static inline void CalculateClipRegion(ListFileView* lfv);
static inline void CalculateItemsArea(ListFileView* lfv);
static inline void CalculateTrackThumb(ListFileView* lfv);
static inline RECT GetThumbRect(ListFileView* lfv);
static inline void SortListFileView(ListFileView* lfv);
static inline int GetNewScrollPos(int ymouse, ListFileView* lfv);
static void CustomSort(PtrVec* tab, size_t nb, size_t sizeElem, CallbackSort funcSort, BOOL isAscending);
static inline int FindIndexHeaderTitle(int x, int initial, ColumnListView* col, int nCol);
void DrawSortArrow(HDC hdc, RECT rcColumn, BOOL isAscending);
static void ResetValue(ListFileView* lfv);
static inline void GetIconSize(int* out);
static RECT GetHeadRect(RECT* bounds);
static inline BOOL MouseHandleColumn(HWND hwnd, ListFileView* lfv, POINT mouse);
static inline void CopyRawToVec(void* raw, size_t n, PtrVec* vec, size_t sizeElement);












void DrawListFileView(Renderer *r, ListFileView* lfv, RECT rcPaint) {

    renderer_fill_rect(r, lfv->bounds, IC_LV_BACKGROUND);
    
    void** rows = lfv->sortedRows.data;
    size_t nb_row = lfv->sortedRows.count;

    if (rows && nb_row > 0)
    {
        int totalContentHeight = (int)nb_row * ROW_HEIGHT;
        float viewHeight = rectF_height(&lfv->itemsArea);

        RectF rowBounds = { 0 };

        IndexRange i_range = GetIndexRange(lfv, rcPaint);

        renderer_clip_rect_push(r, lfv->itemsArea);
        
        for (int i = i_range.start; i <= i_range.end; i++) {

            rowBounds = GetNextRowBounds(i, lfv->scrollPos, lfv->itemsArea);

            void* row = rows[i];

            if (rowBounds.bottom < lfv->itemsArea.top) continue;
            if (rowBounds.top > lfv->itemsArea.bottom) break;

            if (i == lfv->indexRowSelect) {
                renderer_fill_rect(r, rowBounds, IC_LV_ROW_SELECT);
                renderer_draw_rect(r, rowBounds, IC_LV_ROW_SELECT_BORDER, 1.0f);
            }
            else if (i == lfv->indexRowHover)
                renderer_fill_rect(r, rowBounds, IC_LV_ROW_HOVER);

            DrawItem(hdc, row, rowBounds, itemsArea, lfv->columns, lfv->n_columns);
        }
        
        SelectClipRgn(hdc, NULL);

        if (totalContentHeight > viewHeight) {
            DrawScrollBar(hdc, lfv, viewHeight, totalContentHeight);
        }
    }

    FrameRect(hdc, &lfv->bounds, g_brushs[IC_LV_BORDER]);

    DrawHeaderTitle(hdc, lfv->columns, lfv->n_columns, lfv->bounds, lfv->indexColHover, lfv->indexColSort, lfv->ascendingSort);
}

void HandleListViewLButtonDoubleClick(HWND hWnd, int x, int y, ListFileView* lfv) {
    if (PtInRect(&lfv->itemsArea, (POINT) { x, y })) {
        int i = lfv->indexRowSelect;
        SelectItem(hWnd, lfv, y);
        if (i == lfv->indexRowSelect)
        {
            lfv->OnDoubleClickRow(hWnd, lfv);
        }
    }
}

void HandleListViewKeyDown(HWND hwnd, WPARAM wParam, ListFileView* lfv) {
    wchar_t key = GetLetterKey(wParam);

    if (key == 0) {
        SelectRowWithKey(hwnd, wParam, lfv);
    }
    else {
        FindRowWithKey(hwnd, key, lfv);
    }

    
}

void HandleListViewLButtonDown(HWND hWnd, int x, int y, ListFileView* lfv) {
   
    POINT pt = { x, y };

    BOOL headerClick = PtInRect(&lfv->headRect, pt);
    if (headerClick) {
        int i = FindIndexHeaderTitle(x, lfv->headRect.left, lfv->columns, lfv->n_columns);
        
        lfv->indexColSort = i;

        lfv->ascendingSort = !lfv->ascendingSort;
        SortListFileView(lfv);

        InvalidateRect(hWnd, &lfv->bounds, FALSE);
    }

    if (PtInRect(&lfv->itemsArea, pt)) {
        SelectItem(hWnd, lfv, y);
        return;
    }

    if (!lfv->rows || !lfv->enableScroll)
        return;

    BOOL trackClicked = PtInRect(&lfv->sbTrack, pt);
    
    // Thumb is in the Track
    if (!trackClicked)
        return;

    RECT thumb = GetThumbRect(lfv);

    lfv->isDraggingScroll = TRUE;
    if (PtInRect(&thumb, pt)) {
        lfv->dragYOffset = y - thumb.top;

        // Drag out window
        SetCapture(hWnd);
    }
    else 
        lfv->scrollPos = GetNewScrollPos(pt.y, lfv);

    InvalidateRect(hWnd, &lfv->bounds, FALSE);
}

static inline int FindIndexHeaderTitle(int x, int initial, ColumnListView* col, int nCol) {
    int xtest = initial;
    for (int i = 0; i < nCol; i++) {
        if (x >= xtest && x <= xtest + col[i].width) {
            return i;
        }
        xtest += col[i].width;
    }
    return -1;
}

void HandleListViewMouseMove(HWND hWnd, int x, int y, ListFileView* lfv) {

    int newIHover = GetHoverIndex(hWnd, y, lfv);
    if (newIHover != lfv->indexRowHover)
    {
        InvalidatePairItem(hWnd, lfv->itemsArea, lfv->scrollPos, newIHover, lfv->indexRowHover);
        lfv->indexRowHover = newIHover;
    }

    if (MouseHandleColumn(hWnd, lfv, (POINT) { x, y }))
        return;
    
    if (!lfv->isDraggingScroll || !lfv->enableScroll) return;

    int newScrollPos = GetNewScrollPos(y, lfv);

    if (newScrollPos != lfv->scrollPos) {
        lfv->scrollPos = newScrollPos;
        InvalidateRect(hWnd, &lfv->bounds, FALSE);
    }
}

void HandleListViewLButtonUp(HWND hWnd, ListFileView* listView) {
    if (listView->isDraggingScroll) {
        listView->isDraggingScroll = FALSE;
        ReleaseCapture();
        InvalidateRect(hWnd, &listView->bounds, FALSE);
    }
}


void HandleListViewMouseWheel(HWND hWnd, int wheelDelta, LPARAM lParam, ListFileView* lfv) {
    if (!lfv || !lfv->enableScroll) return;
    
    POINT mousePt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };

    ScreenToClient(hWnd, &mousePt);

    if (!PtInRect(&lfv->bounds, mousePt)) {
        return;
    }

    int scrollCrans = wheelDelta / WHEEL_DELTA;

    int linesToScroll = 3;
    int scrollSensitivity = linesToScroll * ROW_HEIGHT;
    int pixelScrollAmount = scrollCrans * scrollSensitivity;

    int newScrollPos = lfv->scrollPos - pixelScrollAmount;

    newScrollPos = CLAMP(newScrollPos, 0, lfv->maxScrollPos);

    if (newScrollPos != lfv->scrollPos) {
        lfv->scrollPos = newScrollPos;
        InvalidateRect(hWnd, &lfv->bounds, FALSE);
    }
}













void UpdateListViewWidthColumn(ListFileView* lfv) {
    for (size_t i = 0; i < lfv->n_columns; i++) {
        lfv->columns[i].width = (int)(RectW(&lfv->bounds) * lfv->columns[i].widthPercent);
    }

    ResetValue(lfv);

    CalculateItemsArea(lfv);

    if (lfv->n_rows > 0) 
        CalculateTrackThumb(lfv);

    CalculateClipRegion(lfv);
}

void UpdateDPIListView() {
    // DPI
    ROW_HEIGHT = DPI_CONST(26);
    GetIconSize(&ICON_SIZE);
    ARROW_WIDTH = DPI_CONST(10);
    ARROW_HEIGHT = DPI_CONST(6);
    ARROW_MARGE_RIGHT = DPI_CONST(10);
    COL_HEADER_HEIGHT = DPI_CONST(28);
    SCROLLBAR_WIDTH = DPI_CONST(11);
}

void UpdateListFileView(HWND hwnd, ListFileView* lfv, FileVec* newlist, BOOL sort)
{
    ResetValue(lfv);

    unsigned nb_elem = (unsigned)newlist->count;

    if (nb_elem <= 0) {
        lfv->n_rows = 0;
    }
    else if (newlist) {

        lfv->rows = newlist->data;
        lfv->n_rows = nb_elem;

        CalculateItemsArea(lfv);

        CalculateTrackThumb(lfv);

        if (sort) {
            SortListFileView(lfv);
        }
        else {
            lfv->scrollPos = lfv->maxScrollPos;
            lfv->indexColSort = -1;
        }

        CalculateClipRegion(lfv);
    }

    InvalidateRect(hwnd, &lfv->bounds, FALSE);
}

void FreeListFileView(ListFileView* lfv) {
    if (lfv->clipRgn) DeleteObject(lfv->clipRgn);
    lfv->rows = NULL;
    lfv->n_rows = 0;
    lfv->row_size = 0;
    lfv->scrollPos = 0;
}
















static void SelectRowWithKey(HWND hwnd, WPARAM wParam, ListFileView* lfv) {
    switch (wParam) {
    case VK_RETURN: {
        lfv->OnDoubleClickRow(hwnd, lfv);
        break;
    }
    case VK_BACK: {
        ElementFile* elem = (ElementFile*)lfv->sortedRows.data[0];
        if (elem->flags & ElementParentDirectory) {
            lfv->indexRowSelect = 0;
            lfv->OnDoubleClickRow(hwnd, lfv);
        }
        break;
    }
    case VK_UP: {
        if (lfv->indexRowSelect > 0) {
            int nextIRowSelect = lfv->indexRowSelect - 1;

            int virtualTop = nextIRowSelect * (ROW_HEIGHT + ROW_GAP);
            BOOL isHiddenRect = virtualTop < lfv->scrollPos;

            if (isHiddenRect) {
                lfv->scrollPos = nextIRowSelect * (ROW_HEIGHT + ROW_GAP);
                InvalidateRect(hwnd, &lfv->bounds, FALSE);
            } else 
                InvalidatePairItem(hwnd, lfv->itemsArea, lfv->scrollPos, lfv->indexRowSelect, nextIRowSelect);
            
            lfv->indexRowSelect = nextIRowSelect;
            
        }
        break;
    }
    case VK_DOWN: {
        if (lfv->indexRowSelect + 1U < lfv->n_rows) {
            int nextIRowSelect = lfv->indexRowSelect + 1;

            int rectTop = nextIRowSelect * (ROW_HEIGHT + ROW_GAP);
            int rectBottom = rectTop + ROW_HEIGHT;
            int virtualBottom = rectBottom - lfv->scrollPos;
            BOOL isHiddenRect = virtualBottom >= RectHeight(&lfv->itemsArea);

            if (isHiddenRect) {
                lfv->scrollPos = min(rectTop, lfv->maxScrollPos);
                InvalidateRect(hwnd, &lfv->bounds, FALSE);
            } else 
                InvalidatePairItem(hwnd, lfv->itemsArea, lfv->scrollPos, lfv->indexRowSelect, nextIRowSelect);
            
            lfv->indexRowSelect = nextIRowSelect;
        }
        break;
    }
    }
}

static void FindRowWithKey(HWND hwnd, wchar_t key, ListFileView* lfv) {
    int iSelect = lfv->indexRowSelect;
    size_t iLimit = lfv->sortedRows.count;

    BOOL isFound = FALSE;

    if (iSelect < 0 || iSelect >= iLimit)
        return;

    int iNext = (iSelect + 1) % iLimit;
    for (iNext; iNext != iSelect; iNext = (iNext + 1) % iLimit) {
        ElementFile* file = lfv->sortedRows.data[iNext];
        wchar_t letterName = file->name[0];

        if (letterName == key || letterName - 32 == key) {
            lfv->indexRowSelect = iNext;

            const int marge_y_selection = ROW_HEIGHT * 3;

            int newScrollPos = iNext * ROW_HEIGHT - marge_y_selection;

            newScrollPos = CLAMP(newScrollPos, 0, lfv->maxScrollPos);

            lfv->scrollPos = newScrollPos;
            InvalidateRect(hwnd, &lfv->bounds, FALSE);
            
            isFound = TRUE;
            break;
        }
    }

    if (!isFound) {
        MessageBeep(MB_ICONHAND);
    }
}

static void SelectItem(HWND hWnd, ListFileView* lfv, int y) {
    int i = GetHoverIndex(hWnd, y, lfv);

    lfv->indexRowSelect = i;
    InvalidateRect(hWnd, &lfv->itemsArea, FALSE);
}

static inline void DrawHeaderTitle(HDC hdc, ColumnListView* col, int nb_col, RECT bounds, int indexHover, int indexSort, BOOL isAscending) {
    
    if (!col || nb_col == 0) return;
    
    RECT headerZone = bounds;
    headerZone.bottom = bounds.top + COL_HEADER_HEIGHT;

    FillRect(hdc, &headerZone, g_brushs[IC_LV_HEAD]);

    const int padding_left = 20;
    int lastX = headerZone.left;

    RECT titleZone = headerZone;
    RECT textZone = headerZone;

    for (int i = 0; i < nb_col; i++) {
        SetTextColor(hdc, g_colors[IC_TEXT_MUTED]);

        MoveHorizontalRect(&titleZone, bounds, col[i].width, lastX);
        MoveHorizontalRect(&textZone , bounds, col[i].width, lastX + padding_left);

        if (i == indexHover)
        {
            FillRect(hdc, &titleZone, g_brushs[IC_LV_HEAD_HOVER]);
        }
        FrameRect(hdc, &titleZone, g_brushs[IC_LV_BORDER]);

        if (i == indexSort) {
            SetTextColor(hdc, g_colors[IC_TEXT]);
            DrawSortArrow(hdc, titleZone, isAscending);
        }
        
        DrawTextW(hdc, col[i].name, -1, &textZone, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        lastX += col[i].width;
    }

    SetTextColor(hdc, g_colors[IC_TEXT]);
}

static inline void DrawScrollBar(HDC hdc, ListFileView* __restrict lfv, int viewHeight, int totalContentHeight) {
    FillRect(hdc, &lfv->sbTrack, g_brushs[IC_LV_TRACK]);

    RECT sbThumb = GetThumbRect(lfv);
    RECT thumbView = { sbThumb.left+1, sbThumb.top+1, sbThumb.right-1, sbThumb.bottom-1 };
    FillRect(hdc, &thumbView, g_brushs[IC_LV_THUMB]);
    
    if (lfv->isDraggingScroll)
        FrameRect(hdc, &thumbView, g_brushs[IC_LV_THUMB_DRAG]);
}

static inline const wchar_t* GetRowTextElementFile(ElementFile* file, int i_col) {
    switch (i_col) {
    case 0:
        return file->name;
    case 1:
        if (file->flags & ElementSystem)
            return L"System File";
        if (file->flags & ElementParentDirectory)
            return L"-";
        if (file->flags & ElementDirWithoutSize)
            return L"pending...";
        StrFormatByteSizeW(file->size, sizeBuffer, ARRAYSIZE(sizeBuffer));
        return sizeBuffer;
    default:
        return L"-";
    }
}

static inline void DrawItem(Renderer* r, void* __restrict row, RECT rowBounds, RECT itemsArea, ColumnListView* col, int n_col) {
    ElementFile* file = (ElementFile*)row;
    DrawColumnImageList(hdc, file->indexIcon, DPI_CONST(5), rowBounds, itemsArea);

    RECT textBounds;

    const int paddingLeft = DPI_CONST(8 + 5);
    int x = paddingLeft + ICON_SIZE;
    const int gap = 16;
    for (int i = 0; i < n_col; i++) {

        int width = col[i].width;
        if (i == 0) width -= paddingLeft + ICON_SIZE;

        textBounds = GetNextTextBounds(x, width, rowBounds, itemsArea);
        
        if (file->flags & ElementDirWithoutSize) {
            SetTextColor(hdc, g_colors[IC_TEXT_MUTED]);
        }
        else {
            SetTextColor(hdc, g_colors[IC_TEXT]);
        }
        
        DrawColumnText(hdc, GetRowTextElementFile(file, i), textBounds);

        x += width + gap;
    }
}

static inline void DrawColumnImageList(Renderer* r, int indexIcon, int paddingLeft, RECT rowBounds, RECT itemsArea) {
    int iconY = rowBounds.top + ((ROW_HEIGHT - ICON_SIZE) / 2);
    ImageList_DrawEx(
        g_systemImageList,
        indexIcon,
        hdc,
        itemsArea.left + paddingLeft,
        iconY,
        0, 0,                        // Native Size
        CLR_NONE,                    // Transparent
        CLR_NONE,                    // Transparent
        ILD_NORMAL | ILD_SCALE      
    );
}

static inline void DrawColumnText(HDC hdc, const wchar_t* __restrict text, RECT textBounds) {
    int decalage = (RectHeight(&textBounds) - g_fontHeight) / 2;
    ExtTextOutW(hdc, textBounds.left, textBounds.top + decalage,
        ETO_CLIPPED,
        &textBounds,
        text,
        (int)wcslen(text),
        NULL);
}

static inline RectF GetNextRowBounds(int i, int scrollPos, const RectF area) {
    RectF rowBounds;
    rowBounds.left = area.left;
    rowBounds.right = area.right;
    rowBounds.top = area.top + (i * (ROW_HEIGHT + ROW_GAP)) - scrollPos;
    rowBounds.bottom = rowBounds.top + ROW_HEIGHT;
    return rowBounds;
}

static inline RECT GetNextTextBounds(int x, int width, RECT rowBounds, RECT itemsArea) {
    RECT textBounds;
    textBounds.left = itemsArea.left + x;
    textBounds.right = itemsArea.left + x + width;
    textBounds.top = rowBounds.top;
    textBounds.bottom = rowBounds.bottom;
    return textBounds;
}

static inline int GetHoverIndex(HWND hWnd, int ymouse, ListFileView* lfv) {
    int localY = ymouse - lfv->itemsArea.top;

    if (localY < 0)
        return -1;

    int virtualY = localY + lfv->scrollPos;

    int newhoverI = virtualY / (ROW_HEIGHT + ROW_GAP);

    return newhoverI;
}

static inline int GetNewScrollPos(int ymouse, ListFileView* lfv) {

    int maxScrollPos = lfv->maxScrollPos;

    int maxThumbY =  lfv->maxThumbY;

    int proposedThumbTop = ymouse - lfv->dragYOffset - lfv->itemsArea.top;
    proposedThumbTop = CLAMP(proposedThumbTop, 0, maxThumbY);

    /*
        maxScrollPos        ==>      maxThumbY
        newScrollPos ??     <==      proposedThumbTop
    */
    return (proposedThumbTop * maxScrollPos) / maxThumbY;
}

static inline void MoveHorizontalRect(RECT* renderer, const RECT limit, int width, int value) {
    renderer->left = value;
    renderer->right = value + width;

    renderer->left = max(renderer->left, limit.left);
    renderer->right = min(renderer->right, limit.right);
}

static inline BOOL MouseHandleColumn(HWND hwnd, ListFileView* lfv, POINT mouse) {
    RECT headRect = lfv->headRect;
    int i_col = -1;
    if (PtInRect(&headRect, mouse))
    {
        i_col = FindIndexHeaderTitle(mouse.x, headRect.left, lfv->columns, lfv->n_columns);
    }

    if (i_col != lfv->indexColHover)
    {
        lfv->indexColHover = i_col;
        InvalidateRect(hwnd, &headRect, FALSE);

        return TRUE;
    }

    return FALSE;
}

static inline void InvalidatePairItem(HWND hwnd, RECT area, int scrollPos, int i1, int i2) {
    
    RECT lastR = area;
    lastR.top += (i1 * (ROW_HEIGHT + ROW_GAP)) - scrollPos;
    lastR.bottom = lastR.top + ROW_HEIGHT;

    RECT newR = area;
    newR.top += (i2 * (ROW_HEIGHT + ROW_GAP)) - scrollPos;
    newR.bottom = newR.top + ROW_HEIGHT;
    
    InvalidateRect(hwnd, &newR, FALSE);
    InvalidateRect(hwnd, &lastR, FALSE);
}

static inline IndexRange GetIndexRange(ListFileView* __restrict lfv, RECT rcPaint) {
    int paintTopVirtual = (rcPaint.top - lfv->itemsArea.top) + lfv->scrollPos;
    int paintBottomVirtual = (rcPaint.bottom - lfv->itemsArea.top) + lfv->scrollPos;

    int fullRowHeight = ROW_HEIGHT + ROW_GAP;

    int startIndex = paintTopVirtual / fullRowHeight;

    // integer division rounding up
    unsigned int endIndex = (paintBottomVirtual + fullRowHeight - 1) / fullRowHeight;

    if (startIndex < 0) startIndex = 0;
    if (endIndex >= lfv->n_rows) endIndex = lfv->n_rows - 1;

    return (IndexRange){ startIndex, endIndex };
}

static inline void CalculateClipRegion(ListFileView* lfv) {
    if (lfv->clipRgn)
    {
        RECT clipRect;
        GetRgnBox(lfv->clipRgn, &clipRect);

        if (EqualRect(&lfv->bounds, &clipRect)) 
            return;
    }

    lfv->clipRgn = CreateRectRgnIndirect(&lfv->itemsArea);
}

static inline void CalculateItemsArea(ListFileView* lfv) {
    lfv->itemsArea = lfv->bounds;
    lfv->itemsArea.top += COL_HEADER_HEIGHT;
    lfv->itemsArea.right -= SCROLLBAR_WIDTH;
}

static inline void CalculateTrackThumb(ListFileView* lfv) {
    RECT itemsArea = lfv->itemsArea;
    RECT bounds = lfv->bounds;
    int dataCount = lfv->n_rows;

    lfv->sbTrack = (RECT){ itemsArea.right, itemsArea.top, bounds.right, itemsArea.bottom };

    int totalContentHeight = dataCount * (ROW_HEIGHT + ROW_GAP);
    int viewHeight = RectHeight(&itemsArea);

    int thumbHeight = (viewHeight * viewHeight) / totalContentHeight;

    lfv->sbThumbHeight = max(thumbHeight, MIN_THUMB_HEIGHT);

    int maxScrollPos = totalContentHeight - viewHeight;
    lfv->maxScrollPos = max(0, maxScrollPos);

    lfv->maxThumbY = viewHeight - lfv->sbThumbHeight;

    lfv->enableScroll = lfv->maxScrollPos > 0;
}


static inline RECT GetThumbRect(ListFileView* lfv) {
    RECT track = lfv->sbTrack;
    
    int maxScrollPos = lfv->maxScrollPos;
    int maxThumbY = lfv->maxThumbY;

    int thumbTop = track.top + (lfv->scrollPos * maxThumbY) / maxScrollPos;

    return (RECT) { track.left, thumbTop, track.right, thumbTop + lfv->sbThumbHeight };
}

static inline void SortListFileView(ListFileView* lfv) {
    if (lfv->n_rows == 0) return;

    lfv->scrollPos = 0;
    ColumnListView* col = lfv->columns + lfv->indexColSort;

    CopyRawToVec(lfv->rows, lfv->n_rows, &lfv->sortedRows, lfv->row_size);
    CustomSort(&lfv->sortedRows, lfv->n_rows, lfv->row_size, col->FuncComparison, lfv->ascendingSort);
}

static void CustomSort(PtrVec* tab, size_t nb, size_t sizeElem, CallbackSort funcSort, BOOL isAscending) {
    
    for (size_t i = 0; i < nb - 1; i++) {

        size_t targetI = i;

        for (size_t j = i + 1; j < nb; j++) {

            void* tab_tI = tab->data[targetI];
            void* tab_j = tab->data[j];

            int valueComparison = funcSort(tab_j, tab_tI, isAscending);

            if (valueComparison < 0) {
                targetI = j;
            }
        }
        
        if (targetI != i) {
            void* temp = tab->data[i];
            tab->data[i] = tab->data[targetI];
            tab->data[targetI] = temp;
        }
    }
}


void DrawSortArrow(HDC hdc, RECT rcColumn, BOOL isAscending) {

    int centerY = rcColumn.top + ((rcColumn.bottom - rcColumn.top) - ARROW_HEIGHT) / 2;
    int arrowRight = rcColumn.right - ARROW_MARGE_RIGHT;
    int arrowLeft = arrowRight - ARROW_WIDTH;

    POINT points[3];
    if (isAscending) {
        points[0].x = arrowLeft + (ARROW_WIDTH / 2); points[0].y = centerY;                 // Sommet
        points[1].x = arrowLeft;                    points[1].y = centerY + ARROW_HEIGHT;   // Bas Gauche
        points[2].x = arrowRight;                   points[2].y = centerY + ARROW_HEIGHT;   // Bas Droite
    }
    else {
        points[0].x = arrowLeft;                    points[0].y = centerY;                 // Haut Gauche
        points[1].x = arrowRight;                   points[1].y = centerY;                 // Haut Droite
        points[2].x = arrowLeft + (ARROW_WIDTH / 2); points[2].y = centerY + ARROW_HEIGHT;   // Pointe Bas
    }

    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, g_brushs[IC_BTN_HOVER_BORDER]);
    HPEN hOldPen = (HPEN)SelectObject(hdc, GetStockObject(NULL_PEN));

    Polygon(hdc, points, 3);

    SelectObject(hdc, hOldBrush);
    SelectObject(hdc, hOldPen);
}

static void ResetValue(ListFileView* lfv) {
    lfv->indexColHover = -1;
    lfv->indexRowHover = -1;
    lfv->indexRowSelect = -1;
    lfv->scrollPos = 0;
    lfv->headRect = GetHeadRect(&lfv->bounds);
}

static RECT GetHeadRect(RECT* bounds) {
    return (RECT) { bounds->left, bounds->top, bounds->right, bounds->top + COL_HEADER_HEIGHT };
}

static inline void GetIconSize(int* out) {
    int width = 0;
    int height = 0;

    if (ImageList_GetIconSize(g_systemImageList, &width, &height)) {
        *out = height;
    }
}

static inline void CopyRawToVec(void* raw, size_t n, PtrVec* vec, size_t sizeElement) {
    vec->count = n;
    VecUpdateCapacity(vec, n);

    for (size_t i = 0; i < n; i++) {
        vec->data[i] = (char*)raw + i * sizeElement;
    }
}