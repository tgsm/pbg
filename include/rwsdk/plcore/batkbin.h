#ifndef RWSDK_PLCORE_BATKBIN_H
#define RWSDK_PLCORE_BATKBIN_H

#include <rwsdk/plcore/batkreg.h>

#ifdef __cplusplus
extern "C" {
#endif

RwInt32 _rwPluginRegistryAddPluginStream(RwPluginRegistry* registry, RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB, RwPluginDataChunkWriteCallBack writeCB, RwPluginDataChunkGetSizeCallBack getSizeCB);
RwInt32 _rwPluginRegistryAddPlgnStrmlwysCB(RwPluginRegistry* registry, RwUInt32 pluginID, RwPluginDataChunkAlwaysCallBack alwaysCB);

#ifdef __cplusplus
}
#endif

#endif
