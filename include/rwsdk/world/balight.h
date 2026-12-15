#ifndef RWSDK_WORLD_BALIGHT_H
#define RWSDK_WORLD_BALIGHT_H

#include <rwsdk/baimage.h>
#include <rwsdk/batypehf.h>
#include <rwsdk/plcore/bamemory.h>
#include <rwsdk/plcore/batkreg.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum RpLightType {
    rpNALIGHTTYPE = 0,
    rpLIGHTDIRECTIONAL = 1,
    rpLIGHTAMBIENT = 2,
    rpLIGHTPOINT = 128,
    rpLIGHTSPOT = 129,
    rpLIGHTSPOTSOFT = 130,
    rpLIGHTTYPEFORCEENUMSIZEINT = 0x7FFFFFFF,
} RpLightType;

typedef enum RpLightFlag {
    rpLIGHTLIGHTATOMICS = (1 << 0),
    rpLIGHTLIGHTWORLD = (1 << 1),
    rpLIGHTFLAGFORCEENUMSIZEINT = 0x7FFFFFFF,
} RpLightFlag;

typedef enum rpLightPrivateFlag {
    rpLIGHTPRIVATENOCHROMA = (1 << 0),
    rpLIGHTPRIVATEFLAGFORCEENUMSIZEINT = 0x7FFFFFFF,
} rpLightPrivateFlag;

typedef struct RpLight {
    RwObjectHasFrame object;
    RwReal radius;
    RwRGBAReal color;
    RwReal minusCosAngle;
    RwLinkList WorldSectorsInLight;
    RwLLLink inWorld;
    RwUInt16 lightFrame;
    RwUInt16 pad;
} RpLight; // size: 0x40

RpLight* RpLightSetRadius(RpLight* light, RwReal radius);
RpLight* RpLightSetColor(RpLight* light, RwRGBAReal* color);
RwReal RpLightGetConeAngle(RpLight* light);
RpLight* RpLightSetConeAngle(RpLight* light, RwReal coneAngle);
RwInt32 RpLightRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB, RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB);
RwInt32 RpLightRegisterPluginStream(RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB, RwPluginDataChunkWriteCallBack writeCB, RwPluginDataChunkGetSizeCallBack getSizeCB);
RwInt32 RpLightSetStreamAlwaysCallBack(RwUInt32 pluginID, RwPluginDataChunkAlwaysCallBack alwaysCB);
RwBool RpLightDestroy(RpLight* light);
RpLight* RpLightCreate(RwUInt32 type);
void* _rpLightClose(void* a0);
void* _rpLightOpen(void* a0, RwUInt32 globalsOffset);

#ifdef __cplusplus
}
#endif

#endif
