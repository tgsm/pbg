#ifndef ENGINE_WRAP_DKW_RGBAREAL_H
#define ENGINE_WRAP_DKW_RGBAREAL_H

#include <rwsdk/baimage.h>
#include "types.h"

class CDKW_RGBAReal : public RwRGBAReal {
public:
    CDKW_RGBAReal();
    CDKW_RGBAReal(const CDKW_RGBAReal& other);
    CDKW_RGBAReal(F32 r, F32 g, F32 b, F32 a);
    ~CDKW_RGBAReal() {}

    void operator=(const CDKW_RGBAReal& other);
    CDKW_RGBAReal& operator*=(const F32& scalar);
};
REQUIRE_SIZE(CDKW_RGBAReal, 0x10);

#endif
