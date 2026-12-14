#pragma once
#include <stdbool.h>

typedef struct RectF RectF;
typedef struct PointF PointF;

struct RectF {
	float left;
	float top;
	float right;
	float bottom;
};

struct PointF {
	float x;
	float y;
};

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

static inline bool rectF_intersect(const RectF* A, const RectF* B) {
	if (A->left <= B->right && A->right >= B->left)
		if (A->top <= B->bottom || A->bottom >= B->top)
			return true;
	return false;
}

static inline RectF rectF_union(const RectF* A, const RectF* B) {
	RectF result = {
		A->left < B->left ? A->left : B->left,
		A->top < B->top ? A->top : B->top,
		A->right > B->right ? A->right : B->right,
		A->bottom > B->bottom ? A->bottom : B->bottom,
	};
	return result;
}