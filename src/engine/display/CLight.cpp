#include <math.h>
#include <new>
#include "engine/display/CLight.h"
#include "engine/display/IImBatch.h"

RwRGBA LightSolidColor = { 0xFF, 0xFF, 0x00, 0xFF };
F32 LightRadius = 100.0f;

namespace DKDSP {

CLight::CLight(ELIGHTTYPE type) {
    m_wrap_light = NULL;
    m_directional = NULL;
    m_point = NULL;
    m_spot = NULL;
    m_softspot = NULL;
    m_type = type;
    m_enabled = FALSE;

    switch (type) {
        case LIGHT_TYPE_DIRECTIONAL:
            CDKW_DirectionalLight::ms_NbObject++;
            m_directional = new (RwEngineInstance->memoryAlloc(CDKW_DirectionalLight::ms_pMemEntry)) CDKW_DirectionalLight(1);
            m_wrap_light = m_directional;
            break;
        case LIGHT_TYPE_POINT:
            CDKW_PointLight::ms_NbObject++;
            m_point = new (RwEngineInstance->memoryAlloc(CDKW_PointLight::ms_pMemEntry)) CDKW_PointLight(128);
            m_wrap_light = m_point;
            break;
        case LIGHT_TYPE_SPOT:
            CDKW_SpotLight::ms_NbObject++;
            m_spot = new (RwEngineInstance->memoryAlloc(CDKW_SpotLight::ms_pMemEntry)) CDKW_SpotLight(129);
            m_wrap_light = m_spot;
            break;
        case LIGHT_TYPE_SOFTSPOT:
            CDKW_SoftSpotLight::ms_NbObject++;
            m_softspot = new (RwEngineInstance->memoryAlloc(CDKW_SoftSpotLight::ms_pMemEntry)) CDKW_SoftSpotLight(130);
            m_wrap_light = m_softspot;
            break;
    }
}

CLight::~CLight() {
    Release();
}

ELIGHTTYPE CLight::GetLightType() {
    return m_type;
}

void CLight::Release() {
    if (m_wrap_light != NULL) {
        delete m_wrap_light;
    }
    m_wrap_light = NULL;

    m_directional = NULL;
    m_point = NULL;
    m_spot = NULL;
    m_softspot = NULL;
}

BOOL CLight::IsEnabled() {
    return m_enabled;
}

void CLight::SetEnabled(BOOL enable) {
    if (m_wrap_light == NULL) {
        return;
    }

    m_enabled = enable;
    if (!m_enabled) {
        m_wrap_light->m_rw_light->object.object.flags = 0;
    } else {
        m_wrap_light->m_rw_light->object.object.flags = rpLIGHTLIGHTATOMICS | rpLIGHTLIGHTWORLD;
    }
}

void CLight::GetSettingsFromLight(ILight* light_) {
    CLight* light = (CLight*)light_;
    if (light == NULL) {
        return;
    }

    SetColor(light->GetColorRed(), light->GetColorGreen(), light->GetColorBlue());
    Affect(light->GetAffected());
    SetRadius(light->GetRadius());
    SetConeAngle(light->GetConeAngle());
}

void CLight::SetColor(F32 red, F32 green, F32 blue) {
    if (m_wrap_light != NULL) {
        CDKW_RGBAReal color(red, green, blue, 1.0f);
        m_wrap_light->SetColor(color);
    }
}

F32 CLight::GetColorRed() {
    if (m_wrap_light == NULL) {
        return 0.0f;
    }
    return m_wrap_light->m_rw_light->color.red;
}

F32 CLight::GetColorGreen() {
    if (m_wrap_light == NULL) {
        return 0.0f;
    }
    return m_wrap_light->m_rw_light->color.green;
}

F32 CLight::GetColorBlue() {
    if (m_wrap_light == NULL) {
        return 0.0f;
    }
    return m_wrap_light->m_rw_light->color.blue;
}

void CLight::Affect(U32 affected) {
    if (m_wrap_light != NULL) {
        m_wrap_light->m_rw_light->object.object.flags = affected;
    }
}

U32 CLight::GetAffected() {
    if (m_wrap_light != NULL) {
        return m_wrap_light->m_rw_light->object.object.flags;
    }
    return 0;
}

void CLight::SetRadius(F32 radius) {
    if (m_point != NULL) {
        RpLightSetRadius(m_point->m_rw_light, radius);
    } else if (m_spot != NULL) {
        RpLightSetRadius(m_spot->m_rw_light, radius);
    } else if (m_softspot != NULL) {
        RpLightSetRadius(m_softspot->m_rw_light, radius);
    }
}

F32 CLight::GetRadius() {
    if (m_point != NULL) {
        return m_point->m_rw_light->radius;
    } else if (m_spot != NULL) {
        return m_spot->m_rw_light->radius;
    } else if (m_softspot != NULL) {
        return m_softspot->m_rw_light->radius;
    } else {
        return 0.0f;
    }
}

void CLight::SetConeAngle(F32 angle) {
    if (m_spot != NULL) {
        RpLightSetConeAngle(m_spot->m_rw_light, angle * 3.1415927f / 180.0f);
    } else if (m_softspot != NULL) {
        RpLightSetConeAngle(m_softspot->m_rw_light, angle * 3.1415927f / 180.0f);
    }
}

F32 CLight::GetConeAngle() {
    if (m_spot != NULL) {
        return RpLightGetConeAngle(m_spot->m_rw_light) * 180.0f / 3.1415927f;
    } else if (m_softspot != NULL) {
        return RpLightGetConeAngle(m_softspot->m_rw_light) * 180.0f / 3.1415927f;
    } else {
        return 0.0f;
    }
}

CDKW_Frame* CLight::GetFrame() {
    if (m_wrap_light != NULL) {
        RwFrame* rw_frame = m_wrap_light->GetRwFrame();
        if (rw_frame != NULL) {
            return CDKW_Frame::GetInstance(rw_frame);
        } else {
            return NULL;
        }
    } else {
        return NULL;
    }
}

void CLight::SetFrame(CDKW_Frame* frame) {
    CDKW_Light* wrap_light = m_wrap_light;
    if (wrap_light != NULL) {
        RwFrame* rw_frame = wrap_light->GetRwFrame();
        if (rw_frame != NULL) {
            CDKW_Frame::GetInstance(rw_frame); // unused
        }

        _rwObjectHasFrameSetFrame(&wrap_light->m_rw_light->object, frame->m_rwframe);
        frame->m_unk8++;
    }
}

extern "C" {
extern RwIm3DVertex* RwIm3DTransform(RwIm3DVertex* vertices, RwUInt32 numVertices, RwUInt32, RwUInt32);
extern RwBool RwIm3DRenderPrimitive(RwPrimitiveType primType);
extern RwBool RwIm3DRenderIndexedPrimitive(RwPrimitiveType primType, RwUInt16* indices, RwUInt32 numIndices);
extern RwBool RwIm3DRenderTriangle(RwUInt16, RwUInt16, RwUInt16);
extern RwBool RwIm3DRenderLine(RwUInt16, RwUInt16);
extern RwBool RwIm3DEnd(void);
}

// Incomplete
void CLight::DrawCone(F32 angle, F32 radius_maybe, F32 a3) {
    RwIm3DVertex vertices[11];
    RwUInt16 indices[30];

    RwMatrix* ltm = RwFrameGetLTM((RwFrame*)m_wrap_light->m_rw_light->object.object.parent);

    for (int i = 1; i < 11; i++) {
        F32 dVar17 = sinf(angle / 180.0f * 3.1415927f);
        F32 dVar12 = cosf(i / 5.0f * 3.1415927f);
        F32 dVar13 = sinf(angle / 180.0f * 3.1415927f);
        F32 dVar10 = sinf(i / 5.0f * 3.1415927f);

        F32 dVar16 = ltm->up.x * (radius_maybe * (dVar10 * dVar13));
        F32 dVar15 = ltm->up.y * (radius_maybe * (dVar10 * dVar13));
        F32 dVar14 = ltm->up.z * (radius_maybe * (dVar10 * dVar13));

        F32 dVar17_ = ltm->right.x * (radius_maybe * (dVar12 * dVar17));
        F32 dVar13_ = ltm->right.y * (radius_maybe * (dVar12 * dVar17));
        F32 dVar12_ = ltm->right.z * (radius_maybe * (dVar12 * dVar17));


        F32 dVar10_ = cosf(angle / 180.0f * 3.1415927f);
        F32 fux0 = a3 * dVar10_ * radius_maybe;
        F32 fux1 = ltm->at.x * fux0;
        F32 fux2 = ltm->at.y * fux0;
        F32 fux3 = ltm->at.z * fux0;

        F32 x = dVar17_ + (dVar16 + (ltm->pos.x + fux1));
        F32 y = dVar13_ + (dVar15 + (ltm->pos.y + fux2));
        F32 z = dVar12_ + (dVar14 + (ltm->pos.z + fux3));
        vertices[i].x = x;
        vertices[i].y = y;
        vertices[i].z = z;
    }

    for (int i = 0; i < 10; i++) {
        indices[i * 3] = 0;
        indices[i * 3 + 1] = (U16)i + 2;
        indices[i * 3 + 2] = (U16)i + 1;
    }
    indices[28] = 1;

    // Need to figure out how to make the compiler avoid unrolling this
    // RwIm3DVertex* vertex = vertices;
    // for (int i = 0; i < 11; i++) {
    //     vertex->r = LightSolidColor.red;
    //     vertex->g = LightSolidColor.green;
    //     vertex->b = LightSolidColor.blue;
    //     vertex->a = 0x80;
    //     vertex++;
    // }

    {
        F32 x = ltm->pos.x;
        F32 y = ltm->pos.y;
        F32 z = ltm->pos.z;
        vertices[0].x = x;
        vertices[0].y = y;
        vertices[0].z = z;
    }

    U32 vertex_alpha_enable;
    RwRenderStateGet(rwRENDERSTATEVERTEXALPHAENABLE, &vertex_alpha_enable);
    if (vertex_alpha_enable != TRUE) {
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);
    }

    U32 src_blend;
    RwRenderStateGet(rwRENDERSTATESRCBLEND, &src_blend);
    if (src_blend != rwBLENDSRCALPHA) {
        RwRenderStateSet(rwRENDERSTATESRCBLEND, (void*)rwBLENDSRCALPHA);
    }

    U32 dest_blend;
    RwRenderStateGet(rwRENDERSTATEDESTBLEND, &dest_blend);
    if (dest_blend != rwBLENDINVSRCALPHA) {
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void*)rwBLENDINVSRCALPHA);
    }

    if (RwIm3DTransform(vertices, 11, 0, 0) != NULL) {
        RwIm3DRenderPrimitive(rwPRIMTYPETRIFAN);
        RwIm3DRenderTriangle(0, 10, 1);
        RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, indices, 30);
        RwIm3DEnd();
    }

    // Need to figure out how to make the compiler avoid unrolling this
    // for (int i = 0; i < 11; i++) {
    //     vertices[i].r = LightSolidColor.red;
    //     vertices[i].g = LightSolidColor.green;
    //     vertices[i].b = LightSolidColor.blue;
    //     vertices[i].a = 0xFF;
    // }

    {
        F32 cos_ = cosf(angle / 180.0f * 3.1415927f);
        F32 scalar = a3 * cos_ * radius_maybe;
        F32 fux1 = ltm->at.x * scalar;
        F32 fux2 = ltm->at.y * scalar;
        F32 fux3 = ltm->at.z * scalar;
        F32 x = ltm->pos.x + fux1;
        F32 y = ltm->pos.y + fux2;
        F32 z = ltm->pos.z + fux3;
        vertices[0].x = x;
        vertices[0].y = y;
        vertices[0].z = z;
    }
    if (RwIm3DTransform(vertices, 11, 0, 2) != NULL) {
        if (a3 > 0.0f) {
            RwIm3DRenderPrimitive(rwPRIMTYPETRIFAN);
            RwIm3DRenderTriangle(0, 10, 1);
        } else {
            RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRIFAN, indices, 30);
        }
        RwIm3DEnd();
    }

    {
        F32 x = ltm->pos.x + (-0.05f * ltm->at.x);
        F32 y = ltm->pos.y + (-0.05f * ltm->at.y);
        F32 z = ltm->pos.z + (-0.05f * ltm->at.z);
        vertices[0].x = x;
        vertices[0].y = y;
        vertices[0].z = z;
    }
    if (RwIm3DTransform(vertices, 11, 0, 2) != NULL) {
        RwIm3DRenderIndexedPrimitive(rwPRIMTYPEPOLYLINE, indices, 30);
        RwIm3DEnd();
    }
}

// Incomplete
void CLight::RenderLightDirectionnal() {
    RwIm3DVertex vertices[41];
    RwUInt16 indices[60];

    LightSolidColor.red = 255.0f * m_wrap_light->m_rw_light->color.red;
    LightSolidColor.green = 255.0f * m_wrap_light->m_rw_light->color.green;
    LightSolidColor.blue = 255.0f * m_wrap_light->m_rw_light->color.blue;

    RwMatrix* ltm = RwFrameGetLTM((RwFrame*)m_wrap_light->m_rw_light->object.object.parent);

    for (int i = 0; i < 40; i += 2) {
        F32 cos_ = cosf(i / 10.0f * 3.1415927f);
        F32 sin_ = sinf(i / 10.0f * 3.1415927f);

        F32 uxs = ltm->up.x * (0.75f * sin_);
        F32 uys = ltm->up.y * (0.75f * sin_);
        F32 uzs = ltm->up.z * (0.75f * sin_);

        F32 rxs = ltm->right.x * (0.75f * cos_);
        F32 rys = ltm->right.y * (0.75f * cos_);
        F32 rzs = ltm->right.z * (0.75f * cos_);

        {
            F32 x = rxs + uxs + ltm->pos.x + (-2.5f * ltm->at.x);
            F32 y = rys + uys + ltm->pos.y + (-2.5f * ltm->at.y);
            F32 z = rzs + uzs + ltm->pos.z + (-2.5f * ltm->at.z);
            vertices[i].x = x;
            vertices[i].y = y;
            vertices[i].z = z;
        }
        {
            F32 x = rxs + uxs + ltm->pos.x + (-4.0f * ltm->at.x);
            F32 y = rys + uys + ltm->pos.y + (-4.0f * ltm->at.y);
            F32 z = rzs + uzs + ltm->pos.z + (-4.0f * ltm->at.z);
            vertices[i + 1].x = x;
            vertices[i + 1].y = y;
            vertices[i + 1].z = z;
        }
    }

    // Need to figure out how to make the compiler avoid unrolling this
    // for (int i = 0; i < 11; i++) {
    //     vertices[i].r = LightSolidColor.red;
    //     vertices[i].g = LightSolidColor.green;
    //     vertices[i].b = LightSolidColor.blue;
    //     vertices[i].a = 0x80;
    // }

    U32 vertex_alpha_enable;
    RwRenderStateGet(rwRENDERSTATEVERTEXALPHAENABLE, &vertex_alpha_enable);
    if (vertex_alpha_enable != TRUE) {
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);
    }

    U32 src_blend;
    RwRenderStateGet(rwRENDERSTATESRCBLEND, &src_blend);
    if (src_blend != rwBLENDSRCALPHA) {
        RwRenderStateSet(rwRENDERSTATESRCBLEND, (void*)rwBLENDSRCALPHA);
    }

    U32 dest_blend;
    RwRenderStateGet(rwRENDERSTATEDESTBLEND, &dest_blend);
    if (dest_blend != rwBLENDINVSRCALPHA) {
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void*)rwBLENDINVSRCALPHA);
    }

    if (RwIm3DTransform(vertices, 40, 0, 0) != NULL) {
        RwIm3DRenderPrimitive(rwPRIMTYPETRISTRIP);
        RwIm3DRenderTriangle(38, 39, 0);
        RwIm3DRenderTriangle(39, 1, 0);
        RwIm3DEnd();
    }

    // Need to figure out how to make the compiler avoid unrolling this
    // for (int i = 0; i < 11; i++) {
    //     vertices[i].r = LightSolidColor.red;
    //     vertices[i].g = LightSolidColor.green;
    //     vertices[i].b = LightSolidColor.blue;
    //     vertices[i].a = 0xFF;
    // }

    {
        F32 x = (ltm->pos.x + -4.0f * ltm->at.x);
        F32 y = (ltm->pos.y + -4.0f * ltm->at.y);
        F32 z = (ltm->pos.z + -4.0f * ltm->at.z);
        vertices[40].x = x;
        vertices[40].y = y;
        vertices[40].z = z;
    }

    for (int i = 0; i < 20; i++) {
        indices[i * 3] = 40;
        indices[i * 3 + 1] = (U16)((i + 1) * 2) + 1;
        indices[i * 3 + 2] = (U16)i + 1;
    }
    indices[58] = 1;
    if (RwIm3DTransform(vertices, 41, 0, 2) != NULL) {
        RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, indices, 60);
        RwIm3DEnd();
    }

    {
        F32 x = (ltm->pos.x + -2.5f * ltm->at.x);
        F32 y = (ltm->pos.y + -2.5f * ltm->at.y);
        F32 z = (ltm->pos.z + -2.5f * ltm->at.z);
        vertices[40].x = x;
        vertices[40].y = y;
        vertices[40].z = z;
    }

    for (int i = 0; i < 20; i++) {
        indices[i * 3] = 40;
        indices[i * 3 + 1] = (U16)(i) * 2;
        indices[i * 3 + 2] = (U16)(i + 1) * 2;
    }
    indices[59] = 0;
    if (RwIm3DTransform(vertices, 41, 0, 2) != NULL) {
        RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, indices, 60);
        RwIm3DEnd();
    }

    DrawCone(45.0f, 1.5f, -2.0f);
}

void CLight::RenderLightOmni() {
    RwIm3DVertex vertices[50];

    LightSolidColor.red = 255.0f * m_wrap_light->m_rw_light->color.red;
    LightSolidColor.green = 255.0f * m_wrap_light->m_rw_light->color.green;
    LightSolidColor.blue = 255.0f * m_wrap_light->m_rw_light->color.blue;

    RwMatrix* ltm = RwFrameGetLTM((RwFrame*)m_wrap_light->m_rw_light->object.object.parent);
    for (int i = 0; i < 50; i++) {
        F32 x, y, temp;

        temp = i / 25.0f * 3.1415927f;
        x = ltm->pos.x + (LightRadius * cosf(temp) * 0.05f);
        y = ltm->pos.y + (LightRadius * sinf(temp) * 0.05f);
        F32 z = ltm->pos.z;

        vertices[i].r = LightSolidColor.red;
        vertices[i].g = LightSolidColor.green;
        vertices[i].b = LightSolidColor.blue;
        vertices[i].a = LightSolidColor.alpha;

        vertices[i].x = x;
        vertices[i].y = y;
        vertices[i].z = z;
    }

    if (RwIm3DTransform(vertices, 50, 0, 2) != NULL) {
        RwIm3DRenderPrimitive(rwPRIMTYPEPOLYLINE);
        RwIm3DRenderLine(49, 0);
        RwIm3DEnd();
    }
}

void CLight::RenderLightSpot() {
    LightSolidColor.red = 255.0f * m_wrap_light->m_rw_light->color.red;
    LightSolidColor.green = 255.0f * m_wrap_light->m_rw_light->color.green;
    LightSolidColor.blue = 255.0f * m_wrap_light->m_rw_light->color.blue;

    if (m_spot != NULL) {
        F32 radius = m_spot->m_rw_light->radius;
        F32 angle = 180.0f * RpLightGetConeAngle(m_spot->m_rw_light) / 3.1415927f;
        DrawCone(angle, 0.05f * radius, 1.0f);
    } else if (m_softspot != NULL) {
        F32 radius = m_softspot->m_rw_light->radius;
        F32 angle = 180.0f * RpLightGetConeAngle(m_softspot->m_rw_light) / 3.1415927f;
        DrawCone(angle, 0.05f * radius, 1.0f);
    }
}

}
