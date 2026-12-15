#ifndef RWSDK_BATYPEHF_H
#define RWSDK_BATYPEHF_H

#include <rwsdk/plcore/bamemory.h>

#ifdef __cplusplus
extern "C" {
#endif

struct RwFrame;

// Not sure where to put this yet
typedef struct RwObject {
    RwUInt8 type;
    RwUInt8 subType;
    RwUInt8 flags;
    RwUInt8 privateFlags;
    void* parent;
} RwObject;

typedef struct RwObjectHasFrame {
    RwObject object;
    RwLLLink lFrame;
    struct RwObjectHasFrame* (*sync)(struct RwObjectHasFrame*);
} RwObjectHasFrame;

void _rwObjectHasFrameSetFrame(RwObjectHasFrame* object, struct RwFrame* frame);
void _rwObjectHasFrameReleaseFrame(RwObjectHasFrame* object);

#ifdef __cplusplus
}
#endif

#endif
