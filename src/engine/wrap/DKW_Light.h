#ifndef ENGINE_WRAP_DKW_LIGHT_H
#define ENGINE_WRAP_DKW_LIGHT_H

#include <rwsdk/world/balight.h>
#include "engine/wrap/DKW_Node3d.h"
#include "types.h"

class CDKW_Light : public CDKW_Node3d {
public:
    RpLight* m_rw_light;

    static int m_LocalOffset;

public:
    CDKW_Light(U32 type);
    CDKW_Light(RpLight* rw_light);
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
};

class CDKW_DirectionalLight : public CDKW_Light {
public:
    static int ms_NbObject;
    static RwFreeList* ms_pMemEntry;
};

class CDKW_PointLight : public CDKW_Light {
public:
    static int ms_NbObject;
    static RwFreeList* ms_pMemEntry;
};

class CDKW_SpotLight : public CDKW_Light {
public:
    static int ms_NbObject;
    static RwFreeList* ms_pMemEntry;
};

class CDKW_SoftSpotLight : public CDKW_Light {
public:
    static int ms_NbObject;
    static RwFreeList* ms_pMemEntry;
};

class CDKW_Lights {
public:
    static BOOL SetupPlugin(); // Fabricated

    static BOOL PluginAttach();
    static BOOL PluginDetach();
};

#endif
