#ifndef ENGINE_WRAP_DKW_LIGHT_H
#define ENGINE_WRAP_DKW_LIGHT_H

#include <rwsdk/world/balight.h>
#include "engine/wrap/DKW_Node3d.h"
#include "engine/wrap/DKW_RGBAReal.h"

class CDKW_Light : public CDKW_Node3d {
public:
    RpLight* m_rw_light;

    static int m_LocalOffset;

public:
    explicit CDKW_Light(U32 type);
    explicit CDKW_Light(RpLight* rw_light);
    virtual ~CDKW_Light();

    virtual RwFrame* GetRwFrame() {
        return (RwFrame*)m_rw_light->object.object.parent;
    }

    static CDKW_Light* GetInstance(RpLight* rw_light);
    static void* DataConstructor(void*, int, int);
    static void* DataDestructor(void*, int, int);
    static void* DataCopier(void*, const void*, int, int);
    static BOOL LightReadStream(void*, int, int);
    static RwStream* DataReadStream(RwStream* stream, int, void*, int, int);
    static RwStream* DataWriteStream(RwStream* stream, int, const void*, int, int);
    static int DataGetStreamSize(const void*, int, int);

    void SetColor(CDKW_RGBAReal color) {
        RpLightSetColor(m_rw_light, &color);
    }
};

class CDKW_DirectionalLight : public CDKW_Light {
public:
    static int ms_NbObject;
    static RwFreeList* ms_pMemEntry;

public:
    CDKW_DirectionalLight(U32 type) : CDKW_Light(type) {}
    virtual ~CDKW_DirectionalLight() {}

    // FIXME: Is there a better way to do this?
    void operator delete(void* ptr) {
        ms_NbObject--;
        RwEngineInstance->memoryFree(ms_pMemEntry, ptr);
    }
};

class CDKW_PointLight : public CDKW_DirectionalLight {
public:
    static int ms_NbObject;
    static RwFreeList* ms_pMemEntry;

public:
    CDKW_PointLight(U32 type) : CDKW_DirectionalLight(type) {}
    virtual ~CDKW_PointLight() {}

    void operator delete(void* ptr) {
        ms_NbObject--;
        RwEngineInstance->memoryFree(ms_pMemEntry, ptr);
    }
};

class CDKW_SpotLight : public CDKW_PointLight {
public:
    static int ms_NbObject;
    static RwFreeList* ms_pMemEntry;

public:
    CDKW_SpotLight(U32 type) : CDKW_PointLight(type) {}
    virtual ~CDKW_SpotLight() {}

    void operator delete(void* ptr) {
        ms_NbObject--;
        RwEngineInstance->memoryFree(ms_pMemEntry, ptr);
    }
};

class CDKW_SoftSpotLight : public CDKW_SpotLight {
public:
    static int ms_NbObject;
    static RwFreeList* ms_pMemEntry;

public:
    CDKW_SoftSpotLight(U32 type) : CDKW_SpotLight(type) {}
    virtual ~CDKW_SoftSpotLight() {}

    void operator delete(void* ptr) {
        ms_NbObject--;
        RwEngineInstance->memoryFree(ms_pMemEntry, ptr);
    }
};

class CDKW_Lights {
public:
    static BOOL SetupPlugin(); // Fabricated

    static BOOL PluginAttach();
    static BOOL PluginDetach();
};

#endif
