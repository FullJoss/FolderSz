#include "theme.h"
#include "progressBar.h"


void progressBar_paint(ProgressBar* prBr, Renderer* renderer) {

	float heightPrBr = 11.0f;
	RectF rcPrBrBg = { 
		prBr->bounds.left, 
		prBr->bounds.bottom - heightPrBr,
		prBr->bounds.right, 
		prBr->bounds.bottom 
	};

	renderer_fill_rect(renderer, prBr->bounds, IC_LV_TRACK);

	float widthPrBr = rcPrBrBg.right - rcPrBrBg.left;
	float widthValue = widthPrBr * prBr->value;
	RectF rcValue = {
		rcPrBrBg.left,
		rcPrBrBg.top,
		rcPrBrBg.left + widthValue,
		rcPrBrBg.bottom
	};

	renderer_fill_rect(renderer, rcValue, IC_LV_ROW_SELECT);
	renderer_draw_rect(renderer, rcValue, IC_LV_THUMB_DRAG, -1.0f);
	renderer_draw_rect(renderer, rcPrBrBg, IC_LV_BORDER, -1.0f);

	renderer_text(renderer, prBr->text, prBr->bounds, IC_TEXT_MUTED);
}