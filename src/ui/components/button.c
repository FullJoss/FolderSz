#include "components/button.h"
#include "window/defs.h"
#include "renderer.h"

ActionResult btn_click_left(Button* button, CompContext ctx);
ActionResult btn_key_down(Button* button, CompContext ctx);
ColorIndex getColorBackground(StateComponent state);
ColorIndex getColorBorder(StateComponent state);
void btn_draw(Button* button, Renderer* renderer);

Button btn_create(const wchar_t* name, ButtonEvent event) {
	static VTableComponent g_btn_vtbl = {
		btn_click_left,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		btn_key_down,
		btn_draw
	};
	
	Button btn = { 0 };
	btn.text = name;
	btn.on_click = event;
	btn.b.vtbl = &g_btn_vtbl;
	btn.b.type = COMP_TYPE_BUTTON;
	btn.b.state = COMP_STATE_IDLE;

	return btn;
}

ActionResult btn_click_left(Button* button, CompContext ctx) {
	button->on_click(button, ctx.win_ctx);
}

ActionResult btn_key_down(Button* button, CompContext ctx) {

}

void btn_draw(Button* button, Renderer* renderer) {
	ColorIndex icBg = getColorBackground(button->b.state);
	ColorIndex icBr = getColorBorder(button->b.state);

	renderer_fill_rect(renderer, button->b.bounds, icBg);
	renderer_draw_rect(renderer, button->b.bounds, icBr, 1.0f);
	renderer_text_centered(renderer, button->text, button->b.bounds, IC_TEXT);
}

static inline ColorIndex getColorBackground(StateComponent state) {
	switch (state) {
	case COMP_STATE_PRESS: return IC_BTN_CLICK;
	case COMP_STATE_HOVER: return IC_BTN_HOVER;
	default:			   return IC_BTN_BACKGROUND;
	}
}

static inline ColorIndex getColorBorder(StateComponent state) {
	return state == COMP_STATE_HOVER ? IC_BTN_HOVER_BORDER : IC_BTN_BORDER;
}