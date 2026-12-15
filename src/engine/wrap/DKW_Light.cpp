#include <new>
#include <rwsdk/batypehf.h>
#include <rwsdk/plcore/babinary.h>
#include "engine/wrap/DKW_Frame.h"
#include "engine/wrap/DKW_InstanceEngine.h"
#include "engine/wrap/DKW_Light.h"

int CDKW_DirectionalLight::ms_NbObject = 0;
RwFreeList* CDKW_DirectionalLight::ms_pMemEntry = NULL;
int CDKW_PointLight::ms_NbObject = 0;
RwFreeList* CDKW_PointLight::ms_pMemEntry = NULL;
int CDKW_SpotLight::ms_NbObject = 0;
RwFreeList* CDKW_SpotLight::ms_pMemEntry = NULL;
int CDKW_SoftSpotLight::ms_NbObject = 0;
RwFreeList* CDKW_SoftSpotLight::ms_pMemEntry = NULL;

struct LightPluginStruct {
    CDKW_Light* light;
    int unk4;
};

int CDKW_Light::m_LocalOffset = -1;

CDKW_Light* CDKW_Light::GetInstance(RpLight* rw_light) {
    return ((LightPluginStruct*)((int)rw_light + CDKW_Light::m_LocalOffset))->light;
}

void* CDKW_Light::DataConstructor(void* object, int, int) {
    if (m_LocalOffset <= 0) {
        return object;
    }

    ((LightPluginStruct*)((int)object + m_LocalOffset))->light = NULL;
    ((LightPluginStruct*)((int)object + m_LocalOffset))->unk4 = 0;
    return object;
}

void* CDKW_Light::DataDestructor(void* object, int, int) {
    if (m_LocalOffset > 0) {
        CDKW_Light* light = ((LightPluginStruct*)((int)object + m_LocalOffset))->light;
        if (light != NULL) {
            light->m_rw_light = NULL;
            delete light;
        }
    }

    return object;
}

void* CDKW_Light::DataCopier(void* dest_object, const void* src_object, int, int) {
    int unk = ((LightPluginStruct*)((int)src_object + m_LocalOffset))->unk4;
    ((LightPluginStruct*)((int)dest_object + m_LocalOffset))->light = CDKW_InstanceEngine::ms_pInstanceEngine->NewLight(dest_object, unk);
    ((LightPluginStruct*)((int)dest_object + m_LocalOffset))->unk4 = unk;
    return dest_object;
}

BOOL CDKW_Light::LightReadStream(void* object, int, int) {
    ((LightPluginStruct*)((int)object + m_LocalOffset))->light = CDKW_InstanceEngine::ms_pInstanceEngine->NewLight(object, 0);
    ((LightPluginStruct*)((int)object + m_LocalOffset))->unk4 = 0;
    return TRUE;
}

static inline BOOL ReadSucceeded(RwStream* stream, U32* dest, int size) {
    return RwStreamReadInt32(stream, dest, size) == NULL ? FALSE : TRUE;
}

RwStream* CDKW_Light::DataReadStream(RwStream* stream, int, void* object, int, int) {
    U32 unk;
    if (!ReadSucceeded(stream, &unk, sizeof(RwUInt8))) {
        return NULL;
    }

    ((LightPluginStruct*)((int)object + m_LocalOffset))->unk4 = unk;
    return stream;
}

static inline BOOL WriteSucceeded(RwStream* stream, U32* src, int size) {
    return RwStreamWriteInt32(stream, src, size) == NULL ? FALSE : TRUE;
}

RwStream* CDKW_Light::DataWriteStream(RwStream* stream, int, const void* object, int, int) {
    U32 unk = ((LightPluginStruct*)((int)object + m_LocalOffset))->unk4;
    if (!WriteSucceeded(stream, &unk, sizeof(RwUInt8))) {
        return NULL;
    }

    return stream;
}

int CDKW_Light::DataGetStreamSize(const void*, int, int) {
    return sizeof(LightPluginStruct);
}

CDKW_Light::CDKW_Light(U32 type) : m_rw_light(NULL) {
    m_rw_light = RpLightCreate(type);
    CDKW_Frame::ms_NbObject++;

    CDKW_Frame* frame = new (RwEngineInstance->memoryAlloc(CDKW_Frame::ms_pMemEntry)) CDKW_Frame;
    RwFrame* rw_frame = GetRwFrame();
    if (rw_frame != NULL) {
        CDKW_Frame::GetInstance(rw_frame); // unused
    }

    _rwObjectHasFrameSetFrame(&m_rw_light->object, frame->m_rwframe);
    frame->m_unk8++;
    ((LightPluginStruct*)((int)m_rw_light + m_LocalOffset))->light = this;
}

CDKW_Light::CDKW_Light(RpLight* rw_light) : m_rw_light(rw_light) {

}

CDKW_Light::~CDKW_Light() {
    if (m_rw_light != NULL) {
        ((LightPluginStruct*)((int)m_rw_light + m_LocalOffset))->light = NULL;
        RwFrame* rw_frame = GetRwFrame();
        CDKW_Frame* frame = (rw_frame != NULL) ? CDKW_Frame::GetInstance(rw_frame) : NULL;
        _rwObjectHasFrameSetFrame(&m_rw_light->object, NULL);
        RpLightDestroy(m_rw_light);

        if (frame != NULL && frame != NULL) {
            if (frame->m_unk8 <= 1) {
                delete frame;
            } else {
                frame->m_unk8--;
            }
        }
    }
}

// Fabricated
BOOL CDKW_Lights::SetupPlugin() {
    CDKW_Light::m_LocalOffset = RpLightRegisterPlugin(sizeof(CDKW_Light), 0x200006, CDKW_Light::DataConstructor, CDKW_Light::DataDestructor, CDKW_Light::DataCopier);
    if (CDKW_Light::m_LocalOffset < 0) {
        return FALSE;
    }

    int offset = RpLightRegisterPluginStream(0x200006, CDKW_Light::DataReadStream, CDKW_Light::DataWriteStream, CDKW_Light::DataGetStreamSize);
    if (offset != CDKW_Light::m_LocalOffset) {
        return FALSE;
    }

    offset = RpLightSetStreamAlwaysCallBack(0x200006, CDKW_Light::LightReadStream);
    if (offset != CDKW_Light::m_LocalOffset) {
        return FALSE;
    }

    return TRUE;
}

BOOL CDKW_Lights::PluginAttach() {
    if (!SetupPlugin()) {
        return FALSE;
    }

    CDKW_DirectionalLight::ms_pMemEntry = RwFreeListCreate(sizeof(CDKW_DirectionalLight), 5, 16);
    CDKW_PointLight::ms_pMemEntry = RwFreeListCreate(sizeof(CDKW_PointLight), 5, 16);
    CDKW_SpotLight::ms_pMemEntry = RwFreeListCreate(sizeof(CDKW_SpotLight), 2, 16);
    CDKW_SoftSpotLight::ms_pMemEntry = RwFreeListCreate(sizeof(CDKW_SoftSpotLight), 2, 16);
    return TRUE;
}

BOOL CDKW_Lights::PluginDetach() {
    RwFreeListDestroy(CDKW_DirectionalLight::ms_pMemEntry);
    RwFreeListDestroy(CDKW_PointLight::ms_pMemEntry);
    RwFreeListDestroy(CDKW_SpotLight::ms_pMemEntry);
    RwFreeListDestroy(CDKW_SoftSpotLight::ms_pMemEntry);
    return TRUE;
}
