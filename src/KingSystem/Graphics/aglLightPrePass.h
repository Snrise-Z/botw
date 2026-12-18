#pragma once

#include <basis/seadTypes.h>
#include <common/aglTextureData.h>
#include <container/seadBuffer.h>
#include <detail/aglUniformBlock.h>
#include <gfx/seadColor.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
class TextureSampler;
}  // namespace agl

namespace agl::lght {

/// Abstract interface of the user light managers, declared in lght/aglLightPrePassLightMgrBase.h.
template <typename Context, typename CallbackArg>
class LightPrePassLightMgrBase;

class LightPrePass : public sead::hostio::Node {
public:
    class Context;
    class CallbackArg;
    class LightInfo;
    class PointLight;
    class SpotLight;
    class ProjLight;

    /// How the shadow of a spot light is filtered.
    enum class ShadowType {
        Normal = 1,
        PCF = 2,
    };

    /// Base class of the managers that store the lights of one light type.
    class LightPrePassLightMgrBase : public sead::hostio::Node {
        SEAD_RTTI_BASE(LightPrePassLightMgrBase)
    public:
        virtual void initialize(LightPrePass* lightPrePass, s32 lightMax, s32 viewNum,
                                sead::Heap* heap);
        virtual void destroy();
        virtual void calc();
        virtual s32 calcView(s32 viewIndex, const Context& context, s32 bufferIndex);
        virtual void updateGPU() const;
        virtual void updateViewGPU(s32 viewIndex, const Context& context) const;
        virtual void draw(agl::DrawContext* drawContext, s32 viewIndex, const Context& context,
                          CallbackArg& callbackArg) const;
        virtual void drawDebug(agl::DrawContext* drawContext, s32 viewIndex,
                               const Context& context) const;
        virtual void drawDebugTest(agl::DrawContext* drawContext, s32 viewIndex,
                                   const Context& context) const;
        virtual s32 getLightType() const;
        virtual sead::SafeString getLabel() const;
        virtual void setValidNum(s32 num);
        virtual s32 getValidNum() const;
        virtual s32 getLightMax() const;
        virtual s32 getDrawLightNum(s32 viewIndex) const;
        virtual void enableLight(s32 index, bool enabled);
        virtual bool isLightEnabled(s32 index) const;
        virtual void setVisible(s32 index, s32 viewIndex, bool visible);
        virtual void setVisibleDirect(s32 index, u32 visible);
        virtual void setVisibleAll(s32 index, bool visible);
        virtual bool isVisible(s32 index, s32 viewIndex) const;
        virtual void genMessage(sead::hostio::Context* context);
        virtual void listenPropertyEvent(const sead::hostio::PropertyEvent* event);

    protected:
        LightPrePass* mLightPrePass = nullptr;  // 0x08
    };

    void setSpotLight(s32 index, const sead::Vector3f& position, const sead::Vector3f& direction,
                      f32 angle, f32 length, const sead::Color4f& diffuse, f32 distDamp,
                      f32 angleDamp, bool enable, const sead::Color4f& specular);
    void setPointLight(s32 index, const sead::Vector3f& position, f32 radius,
                       const sead::Color4f& diffuse, f32 damp, bool enable,
                       const sead::Color4f& specular, f32 specularSize);

    void setSpotLightShadowType(s32 index, ShadowType type, f32 param);
    void setSpotLightShadowMap(s32 index, s32 shadowIndex, const agl::TextureSampler* sampler,
                               const sead::Matrix44f& mtx, bool enable);
    void getSpotLightInfo(s32 index, LightInfo* info) const;

    void setProjLight(s32 index, const sead::Vector3f& position, const sead::Vector3f& direction,
                      const sead::Vector3f& up, const sead::Color4f& diffuse, f32 near, f32 far,
                      f32 fovy, f32 aspect, f32 distDamp, bool enable,
                      const sead::Color4f& specular, agl::TextureSampler* sampler, bool use_texture,
                      const sead::Vector2f& texture_offset, const sead::Vector2f& texture_scale);
    void setProjLight_Ortho(s32 index, const sead::Vector3f& position,
                            const sead::Vector3f& direction, const sead::Vector3f& up,
                            const sead::Color4f& diffuse, f32 near, f32 far, f32 top, f32 bottom,
                            f32 left, f32 right, f32 distDamp, bool enable,
                            const sead::Color4f& specular, agl::TextureSampler* sampler,
                            bool use_texture, const sead::Vector2f& texture_offset,
                            const sead::Vector2f& texture_scale);
    void setProjLightShadowType(s32 index, ShadowType type, f32 param);
    void setProjLightShadowMap(s32 index, s32 shadowIndex, const agl::TextureSampler* sampler,
                               const sead::Matrix44f& mtx, bool enable);
    void getProjLightInfo(s32 index, LightInfo* info) const;

    /// Registers a user light manager; the user managers are updated together with the built-in
    /// point, spot and projected light managers.
    void setUserLightMgr(s32 index,
                         agl::lght::LightPrePassLightMgrBase<Context, CallbackArg>* light_mgr);

    /// Updates the GPU data of the built-in light managers and of every user light manager.
    void updateGPU() const;

    /// Creates the light buffer texture of the given view and returns it.
    agl::TextureData* createLightBuffer_(agl::DrawContext* draw_context, int view_index, u32 width,
                                         u32 height, bool arg1, bool arg2) const;
    /// Releases the light buffer texture that was created for the given view.
    void release(int view_index) const;

    /* 0x08 */ u8 _08[0x10];
    /// Per-view state of the light pre-pass, allocated by initialize.
    /* 0x18 */ sead::Buffer<Context> mContexts;
    /// Internal light managers; mPointLightMgr stores the point lights, mSpotLightMgr the spot
    /// lights and mProjLightMgr the projected lights.
    /* 0x28 */ LightPrePassLightMgrBase* mPointLightMgr;
    /* 0x30 */ LightPrePassLightMgrBase* mSpotLightMgr;
    /* 0x38 */ LightPrePassLightMgrBase* mProjLightMgr;
    /// User light managers, allocated by initialize from the create argument.
    /* 0x40 */ sead::Buffer<agl::lght::LightPrePassLightMgrBase<Context, CallbackArg>*>
        mUserLightMgrs;
    /// Not modelled yet: the four graphics contexts, the debug texture page, the light buffer
    /// and the specular power texture.
    /* 0x50 */ u8 _50[0x8e0 - 0x50];
};
KSYS_CHECK_SIZE_NX150(LightPrePass, 0x8e0);

/// The state of one projected light.
class LightPrePass::ProjLight {
public:
    /// The per-view GPU data of a light.
    struct Ubo {
        /* 0x00 */ u32 mFlag = 0;
        /// The shadow map of the view, set up by setProjLightShadowMap.
        /* 0x08 */ const agl::TextureSampler* mShadowMapSampler;
        /// The per-view copy of the projection texture.
        /* 0x10 */ agl::TextureSampler* mTextureSampler;
        /* 0x18 */ sead::Matrix44f mShadowMtx;
        /* 0x58 */ agl::UniformBlock mBlock;
    };
    KSYS_CHECK_SIZE_NX150(Ubo, 0xd0);

    Ubo* getUbo(s32 viewIndex) {
        return static_cast<u32>(viewIndex) < mViewNum ? &mUbos[viewIndex] : mUbos;
    }
    const Ubo* getUbo(s32 viewIndex) const {
        return static_cast<u32>(viewIndex) < mViewNum ? &mUbos[viewIndex] : mUbos;
    }

    /// Bit 0 is set by the manager's enableLight, the remaining bits configure the light.
    /* 0x000 */ u8 mEnabled = 0;
    /* 0x001 */ u8 _001[0x03];
    /* 0x004 */ u32 mVisibleFlags = 0;
    /* 0x008 */ u8 _008[0x2c];
    /* 0x034 */ sead::Color4f mDiffuse = {0, 0, 0, 1};
    /* 0x044 */ sead::Color4f mSpecular = {0, 0, 0, 1};
    /* 0x054 */ u8 _054[0x44];
    /* 0x098 */ TextureSampler mTextureSampler;
    /* 0x208 */ u8 _208[0x18];
    /* 0x220 */ u32 mViewNum = 0;
    /* 0x224 */ u8 _224[0x04];
    /* 0x228 */ Ubo* mUbos = nullptr;
    /* 0x230 */ u8 _230[0x18];
    /* 0x248 */ sead::BoundBox3f mBounds;
    /* 0x260 */ u8 _260[0x10];
    /* 0x270 */ TextureData mTextureData;
    /* 0x398 */ TextureSampler mShadowMapSampler;
};
KSYS_CHECK_SIZE_NX150(LightPrePass::ProjLight, 0x508);

/// The state of one point light.
class LightPrePass::PointLight {
public:
    /// The per-view GPU data of a light.
    struct Ubo {
        /* 0x00 */ u32 mFlag = 0;
        /* 0x08 */ agl::UniformBlock mBlock;
    };
    KSYS_CHECK_SIZE_NX150(Ubo, 0x80);

    Ubo* getUbo(s32 viewIndex) {
        return static_cast<u32>(viewIndex) < mViewNum ? &mUbos[viewIndex] : mUbos;
    }
    const Ubo* getUbo(s32 viewIndex) const {
        return static_cast<u32>(viewIndex) < mViewNum ? &mUbos[viewIndex] : mUbos;
    }

    /* 0x00 */ u16 mEnabled = 0;
    /* 0x04 */ u32 mVisibleFlags = 0;
    /* 0x08 */ u8 _08[0x08];
    /* 0x10 */ sead::Vector3f mPosition;
    /* 0x1c */ f32 mRadius;
    /* 0x20 */ sead::Color4f mDiffuse = {0, 0, 0, 1};
    /* 0x30 */ sead::Color4f mSpecular = {0, 0, 0, 1};
    /* 0x40 */ f32 mDamp;
    /* 0x44 */ f32 mSpecularSize;
    /* 0x48 */ u32 mViewNum = 0;
    /* 0x50 */ Ubo* mUbos = nullptr;
};
KSYS_CHECK_SIZE_NX150(LightPrePass::PointLight, 0x58);

/// The state of one spot light.
class LightPrePass::SpotLight {
public:
    /// The per-view GPU data of a light.
    struct Ubo {
        /* 0x00 */ u32 mFlag = 0;
        /* 0x04 */ u8 _04[0x54];
        /* 0x58 */ agl::UniformBlock mBlock;
    };
    KSYS_CHECK_SIZE_NX150(Ubo, 0xd0);

    Ubo* getUbo(s32 viewIndex) {
        return static_cast<u32>(viewIndex) < mViewNum ? &mUbos[viewIndex] : mUbos;
    }
    const Ubo* getUbo(s32 viewIndex) const {
        return static_cast<u32>(viewIndex) < mViewNum ? &mUbos[viewIndex] : mUbos;
    }

    /* 0x00 */ u8 mEnabled = 0;
    /* 0x01 */ u8 _01[0x03];
    /* 0x04 */ u32 mVisibleFlags = 0;
    /* 0x08 */ u8 _08[0x08];
    /* 0x10 */ sead::Vector3f mPosition;
    /* 0x1c */ sead::Vector3f mDirection;
    /* 0x28 */ sead::Color4f mDiffuse = {0, 0, 0, 1};
    /* 0x38 */ sead::Color4f mSpecular = {0, 0, 0, 1};
    /* 0x48 */ u8 _48[0x18];
    /* 0x60 */ u32 mViewNum = 0;
    /* 0x68 */ Ubo* mUbos = nullptr;
};
KSYS_CHECK_SIZE_NX150(LightPrePass::SpotLight, 0x70);

}  // namespace agl::lght
