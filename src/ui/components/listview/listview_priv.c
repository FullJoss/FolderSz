#include "components/listview/priv.h"

static inline void customSort(Vec_Ptr* tab, size_t nb, CallbackSort funcSort, BOOL isAscending);
static inline void selectByDir(ListView* lv, int coef);

int search_column_x_collision(LV_Columns* columns, float xmouse, float initial) {
    float xtest = initial;
    for (size_t i = 0; i < columns->count; i++) {
        if (xmouse >= xtest && xmouse <= xtest + columns->ptr[i].width) {
            return i;
        }
        xtest += columns->ptr[i].width;
    }
    return -1;
}

void sort(ListView* lv) {
    if (lv->rows.count <= 0) return;
    //if (lv->columns.idx_sort < 0) return;

    lv->scrollPos = 0;
    LV_Column* col = lv->columns.ptr + lv->columns.idx_sort;

    unsigned row_size = lv->rows.size_item;

    copyRawToVec(lv->rows.ptr, lv->rows.count, &lv->sortedRows, row_size);
    customSort(&lv->sortedRows, lv->sortedRows.count, col->FuncComparison, lv->ascendingSort);
}

void select_item(ListView* lv, int y) {
    int i = search_item_by_coord(lv, y);
    lv->rows.idx_select = i;
}

RectF get_thumb(ListView* lv) {
    RectF track = lv->sbTrack;

    int maxScrollPos = lv->maxScrollPos;
    int maxThumbY = lv->maxThumbY;

    float thumbTop = track.top + (lv->scrollPos * maxThumbY) / maxScrollPos;

    return (RectF) { track.left, thumbTop, track.right, thumbTop + lv->sbThumbHeight };
}

float get_next_scroll(ListView* lv, float ymouse) {

    float maxScrollPos = lv->maxScrollPos;

    float maxThumbY = lv->maxThumbY;

    float proposedThumbTop = ymouse - lv->dragYOffset - lv->itemsArea.top;
    proposedThumbTop = CLAMP(proposedThumbTop, 0.0f, maxThumbY);

    /*
        maxScrollPos        =>>      maxThumbY
        newScrollPos ??     <<=      proposedThumbTop
    */
    return (proposedThumbTop * maxScrollPos) / maxThumbY;
}

int search_item_by_coord(ListView* lv, float y) {
    float localY = y - lv->itemsArea.top;

    if (localY < 0.0f)
        return -1;

    float virtualY = localY + lv->scrollPos;

    int newhoverI = virtualY / (ROW_HEIGHT + ROW_GAP);

    return newhoverI;
}

static void customSort(Vec_Ptr* tab, size_t nb, CallbackSort funcSort, BOOL isAscending) {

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

void copyRawToVec(void* raw, size_t n, Vec_Ptr* vec, size_t sizeElement) {
    vec->count = n;
    VecUpdateCapacity(vec, n);

    for (size_t i = 0; i < n; i++) {
        vec->data[i] = (char*)raw + i * sizeElement;
    }
}


void select_row_by_key(ListView* lv, uint64_t keycode, WindowContext* winCtx) {
    switch (keycode) {
    case KEYCODE_UP:
        selectByDir(lv, -1);
        break;
    case KEYCODE_DOWN:
        selectByDir(lv, 1);
        break;
    }

    if (lv->on_dbl_click_item) {
        switch (keycode) {
        case KEYCODE_RETURN:
            lv->on_dbl_click_item(lv, winCtx);
            break;
        case KEYCODE_BACK: {
            lv->rows.idx_select = -1;
            lv->on_dbl_click_item(lv, winCtx);
            break;
        }
        }
    }
}

bool find_row_by_key(ListView* lv, wchar_t key) {
    if (!lv->rows.get_name) return true;

    int iSelect = lv->rows.idx_select;
    size_t iLimit = lv->sortedRows.count;

    bool isFound = false;

    if (iSelect < 0 || iSelect >= iLimit)
        return;

    int iNext = (iSelect + 1) % iLimit;
    for (iNext; iNext != iSelect; iNext = (iNext + 1) % iLimit) {
        void* prow = lv->sortedRows.data[iNext];
        wchar_t* row_name = lv->rows.get_name(prow);
        wchar_t letterName = (*row_name);

        if (letterName == key || letterName - 32 == key) {
            lv->rows.idx_select = iNext;

            const int marge_y_selection = ROW_HEIGHT * 3;

            float newScrollPos = iNext * ROW_HEIGHT - marge_y_selection;

            newScrollPos = CLAMP(newScrollPos, 0.0f, lv->maxScrollPos);

            lv->scrollPos = newScrollPos;

            isFound = true;
            break;
        }
    }

    return isFound;
}

static inline void selectByDir(ListView* lv, int coef) {
    int nextvalue = lv->rows.idx_select + coef;
    if (nextvalue > 0 && nextvalue < lv->rows.count) {
        int nextIRowSelect = nextvalue;

        float rowTop = nextIRowSelect * (ROW_HEIGHT + ROW_GAP);
        float rowBottom = rowTop + ROW_HEIGHT;
        float virtualBottom = rowBottom - lv->scrollPos;
        bool isHiddenRow = rowTop < lv->scrollPos || virtualBottom >= rectF_height(&lv->itemsArea);

        if (isHiddenRow) {
            lv->scrollPos = min(rowTop, lv->maxScrollPos);
        }

        lv->rows.idx_select = nextIRowSelect;
    }
}
