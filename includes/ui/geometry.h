#pragma once
#include <stdbool.h>

typedef struct {
	float left;
	float top;
	float right;
	float bottom;
} RectF;

typedef struct {
	float x;
	float y;
} PointF;

static inline float rectF_height(RectF* rect) {
	return rect->bottom - rect->top;
}

static inline float rectF_width(RectF* rect) {
	return rect->right - rect->left;
}

static inline bool pt_in_rectF(const RectF* rect, PointF p) {
	if (!rect) return false;

	return (p.x >= rect->left && p.x < rect->right &&
		p.y >= rect->top && p.y < rect->bottom);
}