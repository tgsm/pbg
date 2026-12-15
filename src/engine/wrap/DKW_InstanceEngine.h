#ifndef ENGINE_WRAP_DKW_INSTANCEENGINE_H
#define ENGINE_WRAP_DKW_INSTANCEENGINE_H

#include "engine/wrap/DKW_Camera.h"
#include "engine/wrap/DKW_Frame.h"
#include "engine/wrap/DKW_Geometry.h"
#include "engine/wrap/DKW_Material.h"
#include "engine/wrap/DKW_World.h"

// TODO
class CDKW_InstanceEngine {
public:
    static CDKW_InstanceEngine* ms_pInstanceEngine;

public:
    virtual CDKW_Frame* NewFrame(void*, U32);
    virtual CDKW_Material* NewMaterial(void*, U32);
    virtual CDKW_Camera* NewCamera(void*, U32);
    virtual CDKW_World* NewWorld(void*, U32);
    virtual CDKW_Atomic* NewAtomic(void*, U32);
    virtual CDKW_Clump* NewClump(void*, U32);
    virtual CDKW_Geometry* NewGeometry(void*, U32);
    virtual CDKW_Light* NewLight(void*, U32);
    virtual void* /*CDKW_WorldSector**/ NewWorldSector(void*, U32);
};

#endif
