#ifndef ENGINE_DISPLAY_CLIGHT_H
#define ENGINE_DISPLAY_CLIGHT_H

#include "engine/display/ILight.h"
#include "engine/wrap/DKW_Light.h"

namespace DKDSP {

class CLight : public ILight {
public:
    CDKW_Light* m_wrap_light;
    CDKW_DirectionalLight* m_directional;
    CDKW_PointLight* m_point;
    CDKW_SpotLight* m_spot;
    CDKW_SoftSpotLight* m_softspot;
    BOOL m_enabled;
    ELIGHTTYPE m_type;

public:
    CLight(ELIGHTTYPE type);
    ~CLight();

    virtual CDKW_Frame* GetFrame();
    virtual void SetFrame(CDKW_Frame* frame);
    virtual ELIGHTTYPE GetLightType();
    virtual void Release();
    virtual BOOL IsEnabled();
    virtual void GetSettingsFromLight(ILight* light);
    virtual void SetColor(F32 red, F32 green, F32 blue);
    virtual F32 GetColorRed();
    virtual F32 GetColorGreen();
    virtual F32 GetColorBlue();
    virtual void Affect(U32 affected);
    virtual U32 GetAffected();
    virtual void SetRadius(F32 radius);
    virtual F32 GetRadius();
    virtual void SetConeAngle(F32 angle);
    virtual F32 GetConeAngle();

    void SetEnabled(BOOL enable);
    void DrawCone(F32 angle, F32 radius_maybe, F32);
    void RenderLightDirectionnal();
    void RenderLightOmni();
    void RenderLightSpot();
};
REQUIRE_SIZE(CLight, 0x24);

}

#endif
