#include "wrap/DKW_RGBAReal.h"

CDKW_RGBAReal DKW_RGBAREAL_WHITE = CDKW_RGBAReal(1.0f, 1.0f, 1.0f, 1.0f);
CDKW_RGBAReal DKW_RGBAREAL_RED = CDKW_RGBAReal(1.0f, 0.0f, 0.0f, 1.0f);
CDKW_RGBAReal DKW_RGBAREAL_GREEN = CDKW_RGBAReal(0.0f, 1.0f, 0.0f, 1.0f);
CDKW_RGBAReal DKW_RGBAREAL_BLUE = CDKW_RGBAReal(0.0f, 0.0f, 1.0f, 1.0f);
CDKW_RGBAReal DKW_RGBAREAL_BLACK = CDKW_RGBAReal(0.0f, 0.0f, 0.0f, 1.0f);
CDKW_RGBAReal DKW_RGBAREAL_GREY = CDKW_RGBAReal(0.5f, 0.5f, 0.5f, 1.0f);
CDKW_RGBAReal DKW_RGBAREAL_FORCEBLACK = CDKW_RGBAReal(-1.0f, -1.0f, -1.0f, 1.0f);

CDKW_RGBAReal::CDKW_RGBAReal() {
    red = 0.5f;
    green = 0.5f;
    blue = 0.5f;
    alpha = 1.0f;
}

CDKW_RGBAReal::CDKW_RGBAReal(const CDKW_RGBAReal& other) {
    red = other.red;
    green = other.green;
    blue = other.blue;
    alpha = other.alpha;
}

CDKW_RGBAReal::CDKW_RGBAReal(F32 r, F32 g, F32 b, F32 a) {
    red = r;
    green = g;
    blue = b;
    alpha = a;
}

void CDKW_RGBAReal::operator=(const CDKW_RGBAReal& other) {
    red = other.red;
    green = other.green;
    blue = other.blue;
    alpha = other.alpha;
}

CDKW_RGBAReal& CDKW_RGBAReal::operator*=(const F32& scalar) {
    red *= scalar;
    green *= scalar;
    blue *= scalar;
    alpha *= scalar;
    return *this;
}
