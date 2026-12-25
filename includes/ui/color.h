#pragma once
#include <stdint.h>

typedef struct Color Color;

struct Color {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};

#ifdef __cplusplus
extern "C" {
#endif

    static inline Color color(uint8_t r, uint8_t g, uint8_t b) {
        Color c = { r, g, b, 255 };
        return c;
    }

    static inline void color_to_float(const Color* color, float out[4]) {
        static const float coef = 1.0f / 255.0f;
        out[0] = color->r * coef;
        out[1] = color->g * coef;
        out[2] = color->b * coef;
        out[3] = color->a * coef;
    }

#ifdef __cplusplus
}
#endif