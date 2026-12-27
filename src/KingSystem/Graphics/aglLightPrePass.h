#pragma once

#include <basis/seadTypes.h>
#include <common/aglGPUMemAddr.h>
#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <common/aglTextureData.h>
#include <container/seadBuffer.h>
#include <detail/aglUniformBlock.h>
#include <gfx/seadColor.h>
#include <gfx/seadGraphicsContext.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <utility/aglParameter.h>

#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
class ShaderProgram;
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
    class CreateArg;
    class LightInfo;
    class PointLight;
    class SpotLight;
    class ProjLight;
    class PointLightMgr;
    class SpotLightMgr;
    class ProjLightMgr;

    /// The options of the light pre-pass. They are read from the parameter file, so the bits have
    /// no setter on the class.
    enum Flag : u32 {
        /// Samples the texture that draw() is given first with linear filtering instead of point
        /// filtering.
        Flag_LinearFilter0 = 1 << 3,
        /// Samples the texture that draw() is given second with linear filtering.
        Flag_LinearFilter1 = 1 << 4,
        /// Binds the depth target of the view as the depth buffer of the light buffer render
        /// buffer,
        /// so the lights are depth-tested against the scene.
        Flag_DepthTest = 1 << 5,
        /// Draws the light volumes with the debug shaders.
        Flag_DrawDebug = 1 << 7,
        /// Renders the light buffer in a floating point format, uses the graphics contexts that are
        /// set up for the light shader and keeps a second light buffer per view.
        Flag_Hdr = 1 << 8,
        /// Keeps a second light buffer per view, which holds the lights of the second light shader
        /// variation.
        Flag_SecondBuffer = 1 << 9,
        /// Draws the light volumes with the debug test shader.
        Flag_DrawDebugTest = 1 << 10,
        /// Draws into a light buffer that the caller created with createLightBuffer_() itself: no
        /// light buffer is created or cleared, the depth target is neither bound nor invalidated
        /// and the light shader does not apply its graphics context.
        Flag_ExternalBuffer = 1 << 20,
        /// Enables the driver tiled cache while the lights of the view are drawn.
        Flag_TiledCaching = 1 << 21,
    };

    /// The built-in light manager and shader families.
    enum class LightType : u32 {
        Point = 0,
        Spot = 1,
        Projected = 2,
    };

    /// The shadow mode sent to the spot and projected light shaders.
    enum class ShadowType {
        None = 0,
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

    LightPrePass();
    virtual ~LightPrePass();

    /// Allocates the per-view state and the light managers from the create argument.
    void initialize(const CreateArg& arg, sead::Heap* heap);

    /// Switches the light buffer and the uniform block of every view to the other buffer.
    void calc();

    /// Updates the view frustum of the given view and recalculates its light data.
    void calcContext(s32 view_index, const sead::Matrix34f& view, const sead::Matrix44f& proj,
                     f32 near, f32 far, f32 fovy, f32 aspect, const sead::Vector2f& offset);

    void setSpotLight(s32 index, const sead::Vector3f& position, const sead::Vector3f& direction,
                      f32 angle, f32 length, const sead::Color4f& diffuse, f32 distDamp,
                      f32 angleDamp, bool enable_specular, const sead::Color4f& specular);
    void setPointLight(s32 index, const sead::Vector3f& position, f32 radius,
                       const sead::Color4f& diffuse, f32 damp, bool enable,
                       const sead::Color4f& specular, f32 specularSize);

    void setSpotLightShadowType(s32 index, ShadowType type, f32 sample_offset);
    void setSpotLightShadowMap(s32 index, s32 view_index, const agl::TextureSampler* sampler,
                               const sead::Matrix44f& matrix, bool black_border);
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
    void setProjLightShadowType(s32 index, ShadowType type, f32 sample_offset);
    void setProjLightShadowMap(s32 index, s32 view_index, const agl::TextureSampler* sampler,
                               const sead::Matrix44f& matrix, bool black_border);
    void getProjLightInfo(s32 index, LightInfo* info) const;

    /// Selects a shader variation for a built-in light volume.
    static const ShaderProgram* getShader(LightType type, bool specular, bool has_specular_size,
                                          bool has_texture, bool transform_texture,
                                          ShadowType shadow, bool ortho, bool hdr);

    /// Registers a user light manager; the user managers are updated together with the built-in
    /// point, spot and projected light managers.
    void setUserLightMgr(s32 index,
                         agl::lght::LightPrePassLightMgrBase<Context, CallbackArg>* light_mgr);

    /// Binds the callback that runs after the light managers drew their lights. The delegate is
    /// constructed inside the pass so the owner must outlive it.
    template <typename T>
    void setAfterDrawCallback(const T* instance, void (T::*method)(const CallbackArg&) const) {
        mAfterDrawCallback =
            new (mAfterDrawCallbackStorage) sead::Delegate1<const T, const CallbackArg&>(
                instance, reinterpret_cast<void (T::*)(const CallbackArg&)>(method));
    }

    /// Updates the GPU data of the built-in light managers and of every user light manager.
    void updateGPU() const;

    /// Updates the uniform block and the GPU data of the light managers of the given view.
    void updateViewGPU(s32 view_index) const;

    /// Clears the light buffer of the given view.
    void clearLightBuffer(agl::DrawContext* draw_context, s32 view_index) const;

    /// Draws the light volumes of the given view into its light buffer. \a texture0 and
    /// \a texture1 are the textures the light shaders read as their first and second sampler and
    /// \a depth_target is the depth target the lights are tested against.
    void draw(agl::DrawContext* draw_context, s32 view_index, const agl::TextureData& texture0,
              const agl::RenderTargetDepth& depth_target, const agl::TextureData& texture1) const;

    /// Draws the light volumes of the given view with the debug shaders.
    void drawDebug(agl::DrawContext* draw_context, s32 view_index) const;

    /// Creates the light buffer texture of the given view and applies it to the render targets of
    /// the view. draw() uses it for its own light buffer; gsys::GBuffer calls it instead when the
    /// light pre-pass renders into the G-Buffer's pre-shading buffer.
    agl::TextureData* createLightBuffer_(agl::DrawContext* draw_context, s32 view_index, u32 width,
                                         u32 height, bool clear, bool use_main_allocator) const;

    /// Releases the light buffer texture that was created for the given view.
    void release(s32 view_index) const;

    /// The state of the given view; an out-of-range index selects the first view.
    Context& getContext(s32 view_index) const {
        return static_cast<u32>(view_index) < static_cast<u32>(mContexts.size()) ?
                   mContexts[view_index] :
                   *mContexts.getBufferPtr();
    }

    /// True if the built-in light manager of the given light type draws its lights.
    bool isLightTypeEnabled(s32 light_type) const {
        const u8 enabled = (1 << light_type) & mLightTypeMask;
        return enabled;
    }

    /// Bit 0 of the light buffer state enables the change tracking and bit 1 records that a light
    /// buffer of the pass was created or released since calc() last cleared it.
    /* 0x08 */ u32 mFlags = 0x220;
    /* 0x0c */ mutable u32 mLightBufferState = 0;
    /// One bit per light type (1 << getLightType()) that the built-in light managers draw.
    /* 0x10 */ u8 mLightTypeMask = 0;
    /* 0x11 */ u8 _11[0x07];
    /// Per-view state of the light pre-pass, allocated by initialize.
    /* 0x18 */ mutable sead::Buffer<Context> mContexts;
    /// Internal light managers; mPointLightMgr stores the point lights, mSpotLightMgr the spot
    /// lights and mProjLightMgr the projected lights.
    /* 0x28 */ LightPrePassLightMgrBase* mPointLightMgr;
    /* 0x30 */ LightPrePassLightMgrBase* mSpotLightMgr;
    /* 0x38 */ LightPrePassLightMgrBase* mProjLightMgr;
    /// User light managers, allocated by initialize from the create argument.
    /* 0x40 */ sead::Buffer<agl::lght::LightPrePassLightMgrBase<Context, CallbackArg>*>
        mUserLightMgrs;
    /// The shader gets the reciprocal of this value, or zero while it is not positive.
    /* 0x50 */ f32 mSpecularPowerScale = 1.0f;
    /* 0x54 */ u32 _54 = 1;
    /// The graphics contexts of the four ways the lights are drawn: without and with depth testing,
    /// then the same two for the second light buffer.
    /* 0x58 */ sead::GraphicsContext mGraphicsContext0;
    /* 0xcc */ sead::GraphicsContext mGraphicsContext1;
    /* 0x140 */ sead::GraphicsContext mGraphicsContext2;
    /* 0x1b4 */ sead::GraphicsContext mGraphicsContext3;
    /// The pages of the debug textures of the views.
    /* 0x228 */ utl::DebugTexturePage mDebugTexturePage;
    /// The width of the specular power texture, which is sampled by roughness.
    /* 0x468 */ u32 mSpecularPowerTexWidth = 0;
    /// The CPU access to the storage of the specular power texture.
    /* 0x470 */ GPUMemAddrBase mSpecularPowerTexMem;
    /// Not modelled yet: the constructor clears this member, which no decompiled code reads.
    /* 0x488 */ u8 _488[0x08] = {};
    /// The specular power texture the light shaders read.
    /* 0x490 */ TextureData mSpecularPowerTextureData;
    /// The sampler of the specular power texture that the light shaders read.
    /* 0x5b8 */ TextureSampler mSpecularPowerSampler;
    /// The curves that map the roughness to the specular power and to its intensity.
    /* 0x728 */ utl::ParameterCurve<2> mSpecularPowerCurve;
    /// The scale and bias the curves of the specular power texture are applied with.
    /* 0x870 */ sead::Vector2f mSpecularPowerCurveParam0 = {0.0f, 0.0f};
    /* 0x878 */ sead::Vector2f mSpecularPowerCurveParam1 = {0.0f, 0.0f};
    /// Called with the draw callback argument before the light managers draw their lights.
    /* 0x880 */ sead::IDelegate1<const CallbackArg&>* mBeforeDrawCallback = nullptr;
    /// Called with the draw callback argument after the light managers drew their lights.
    /* 0x888 */ sead::IDelegate1<const CallbackArg&>* mAfterDrawCallback = nullptr;
    /// Storage of the delegates the draw callbacks are constructed in.
    /* 0x890 */ u8 mBeforeDrawCallbackStorage[0x20];
    /* 0x8b0 */ u8 mAfterDrawCallbackStorage[0x20];
    /// Set to 1 by the constructor and by initialize(); no decompiled code reads it yet.
    /* 0x8d0 */ u8 mEnableSpecularPowerTex = 1;
    /* 0x8d1 */ u8 _8d1[0x03];
    /// The index of the view buffer the light managers write in calcView() and updateViewGPU().
    /* 0x8d4 */ u32 mBufferIndex = 0;
    /// The tile size the driver tiled cache is set up with while the lights of the view are drawn.
    /* 0x8d8 */ u32 mTiledCachingWidth = 0x40;
    /* 0x8dc */ u32 mTiledCachingHeight = 0x40;

private:
    /// Fills in the table that maps the shader variations to their programs.
    static void InitializeShaderVariationTable_();
    static void GetShader_(const ShaderProgram** program, LightType type, bool specular,
                           bool has_specular_size, bool has_texture, bool transform_texture,
                           ShadowType shadow, bool ortho, bool hdr);

    /// Recalculates the uniform block data and the light data of the given view.
    void calcContext_(s32 view_index);

    /// Updates the specular power texture from the curves and applies it to its sampler.
    void updateSpecPowTex_();

    /// Records that a light buffer of the pass changed while the change tracking is enabled.
    void markLightBufferChanged_() const {
        if (mLightBufferState & 1)
            mLightBufferState |= 2;
    }

    /// Returns the manager as the concrete light manager type that stores the given light type, or
    /// null when the pass has a manager of another type in the slot.
    template <typename T>
    static T* castLightMgr_(LightPrePassLightMgrBase* mgr) {
        const sead::RuntimeTypeInfo::Interface* const type_info = T::getRuntimeTypeInfoStatic();
        return mgr->checkDerivedRuntimeTypeInfo(type_info) ? static_cast<T*>(mgr) : nullptr;
    }
};
KSYS_CHECK_SIZE_NX150(LightPrePass, 0x8e0);

/// The create argument of a light pre-pass: the number of lights of each type, of views and of
/// user light managers.
class LightPrePass::CreateArg {
public:
    /* 0x00 */ s32 mPointLightNum;
    /* 0x04 */ s32 mSpotLightNum;
    /* 0x08 */ s32 mProjLightNum;
    /* 0x0c */ s32 mViewNum;
    /* 0x10 */ s32 mUserLightMgrNum;
};
KSYS_CHECK_SIZE_NX150(LightPrePass::CreateArg, 0x14);

/// The state of the light pre-pass for one view: the view frustum, the uniform block and the
/// textures the lights of the view are drawn with.
class LightPrePass::Context {
public:
    /// The state of the light buffer of the view.
    enum State : u32 {
        /// A light buffer texture has been created for the view.
        State_BufferCreated = 1 << 0,
        /// The light buffer has to be released when the light pre-pass of the view is finished.
        State_ReleasePending = 1 << 1,
        /// The light pre-pass of the view is drawing with the light buffer.
        State_InUse = 1 << 2,
    };

    /* 0x000 */ cull::ViewFrustumCulling mViewFrustum;
    /// The uniform block of the light shaders of the view.
    /* 0x238 */ agl::UniformBlock mUniformBlock;
    /// The sampler of the light buffer texture that createLightBuffer_() allocates.
    /* 0x2b0 */ TextureSampler mLightBufferSampler;
    /// The sampler of the texture draw() is given first; the light shaders read it as their first
    /// sampler.
    /* 0x420 */ TextureSampler mInputSampler0;
    /// The sampler of the texture draw() is given second; the light shaders read it as their second
    /// sampler.
    /* 0x590 */ TextureSampler mInputSampler1;
    /// The light buffer texture of the view, owned by the dynamic texture allocator.
    /* 0x700 */ mutable TextureData* mLightBufferTextureData;
    /// The render buffer the light buffer is rendered and cleared with.
    /* 0x708 */ RenderBuffer mRenderBuffer;
    /// The light buffer of the view and, with Flag_SecondBuffer, the buffer of the second light
    /// shader variation.
    /* 0x770 */ RenderTargetColor mColorTarget0;
    /* 0x8e8 */ RenderTargetColor mColorTarget1;
    /// The depth target the lights are tested against with Flag_DepthTest.
    /* 0xa60 */ RenderTargetDepth mDepthTarget;
    /// The graphics context of the view; initialize() sets it up for the light shader.
    /* 0xbd8 */ sead::GraphicsContext mGraphicsContext;
    /// Bit 0 is set while no light of the view is drawn.
    /* 0xc4c */ u32 mDrawFlags = 0;
    /// The state of the light buffer; see State.
    /* 0xc50 */ mutable u32 mState = 0;
    /// The inputs (a depth target was given, depth only) of the graphics context the light shader
    /// was last applied with.
    /* 0xc54 */ mutable u8 mHasDepthTarget;
    /* 0xc55 */ mutable u8 mDepthOnly;
    /* 0xc56 */ u8 _c56[0x02];
    /// The view matrix the light data of the view was last updated with.
    /* 0xc58 */ sead::Matrix34f mLastViewMatrix;
    /// The view-projection matrix of the view, transposed as the light shaders expect it.
    /* 0xc88 */ sead::Matrix44f mViewProjMatrix;
    /// The terms of the view's projection the light shaders reconstruct the view-space position
    /// with; calcContext_() derives them from the view frustum.
    /* 0xcc8 */ f32 mProjOffsetX;
    /* 0xccc */ f32 mProjOffsetY;
    /* 0xcd0 */ f32 mDepthScale;
    /* 0xcd4 */ f32 mDepthLength;
    /* 0xcd8 */ f32 mInvDepthLength;
    /* 0xcdc */ f32 mFovyAspect;
    /// The sign the light shaders multiply the tangent of half the field of view with.
    /* 0xce0 */ f32 mDepthSign;
};
KSYS_CHECK_SIZE_NX150(LightPrePass::Context, 0xce8);

/// The state of one projected light.
class LightPrePass::ProjLight {
public:
    enum Flag : u8 {
        Flag_Specular = 1 << 1,
        Flag_Ortho = 1 << 2,
        Flag_TextureTransform = 1 << 4,
    };

    /// The per-view GPU data of a light.
    struct Ubo {
        /* 0x00 */ u32 mFlag = 0;
        /// The shadow map of the view, set up by setProjLightShadowMap.
        /* 0x08 */ const agl::TextureSampler* mShadowMapSampler;
        /// The per-view sampler used for depth comparisons against the supplied shadow map.
        /* 0x10 */ agl::TextureSampler* mShadowCompareSampler;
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
    /* 0x008 */ u8 _008[0x08];
    /* 0x010 */ sead::Vector3f mPosition;
    /* 0x01c */ sead::Vector3f mDirection;
    /* 0x028 */ sead::Vector3f mUp;
    /* 0x034 */ sead::Color4f mDiffuse = {0, 0, 0, 1};
    /* 0x044 */ sead::Color4f mSpecular = {0, 0, 0, 1};
    /* 0x054 */ sead::Vector3f mNormalizedDirection;
    /* 0x060 */ sead::Vector3f mNormalizedUp;
    /* 0x06c */ f32 mNear;
    /* 0x070 */ f32 mFar;
    /* 0x074 */ f32 mFovy;
    /* 0x078 */ f32 mAspect;
    /* 0x07c */ f32 mTop;
    /* 0x080 */ f32 mBottom;
    /* 0x084 */ f32 mLeft;
    /* 0x088 */ f32 mRight;
    /* 0x08c */ f32 mDistDamp;
    /* 0x090 */ bool mHasTexture;
    /* 0x098 */ TextureSampler mTextureSampler;
    /* 0x208 */ sead::Vector2f mTextureOffset;
    /* 0x210 */ sead::Vector2f mTextureScale;
    /* 0x218 */ ShadowType mShadowType;
    /* 0x21c */ f32 mShadowSampleOffset;
    /* 0x220 */ u32 mViewNum = 0;
    /* 0x224 */ u8 _224[0x04];
    /* 0x228 */ Ubo* mUbos = nullptr;
    /// For a perspective projection the ratio of half-height to far distance is tan(fovy / 2).
    /* 0x230 */ f32 mFarHalfHeightRatio;
    /* 0x234 */ sead::Vector3f mProjectionOrigin;
    /* 0x240 */ f32 mFarHalfWidth;
    /* 0x244 */ f32 mFarHalfHeight;
    /* 0x248 */ sead::BoundBox3f mBounds;
    /// The optional texture loaded through the projected light's debug interface.
    /* 0x260 */ bool mHasTextureOverride;
    /* 0x268 */ u8* mTextureOverrideFile;
    /* 0x270 */ TextureData mTextureOverrideData;
    /* 0x398 */ TextureSampler mTextureOverrideSampler;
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
        /* 0x08 */ const agl::TextureSampler* mShadowMapSampler;
        /* 0x10 */ agl::TextureSampler* mShadowCompareSampler;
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

    /* 0x00 */ u8 mEnabled = 0;
    /* 0x01 */ u8 _01[0x03];
    /* 0x04 */ u32 mVisibleFlags = 0;
    /* 0x08 */ u8 _08[0x08];
    /* 0x10 */ sead::Vector3f mPosition;
    /* 0x1c */ sead::Vector3f mDirection;
    /* 0x28 */ sead::Color4f mDiffuse = {0, 0, 0, 1};
    /* 0x38 */ sead::Color4f mSpecular = {0, 0, 0, 1};
    /* 0x48 */ f32 mHalfAngle;
    /* 0x4c */ f32 mLength;
    /* 0x50 */ f32 mDistDamp;
    /* 0x54 */ f32 mAngleDamp;
    /* 0x58 */ ShadowType mShadowType;
    /* 0x5c */ f32 mShadowSampleOffset;
    /* 0x60 */ u32 mViewNum = 0;
    /* 0x68 */ Ubo* mUbos = nullptr;
};
KSYS_CHECK_SIZE_NX150(LightPrePass::SpotLight, 0x70);

/// The state getSpotLightInfo/getProjLightInfo report to the caller: the light volume that the
/// masked lights build their shadow camera and projection from.
class LightPrePass::LightInfo {
public:
    /* 0x00 */ u32 mType;
    /// Set for a projected light whose projection is orthogonal instead of perspective.
    /* 0x04 */ u32 mIsOrtho;
    /* 0x08 */ sead::Vector3f mPosition;
    /* 0x14 */ sead::Vector3f mDirection;
    /* 0x20 */ sead::Vector3f mUp;
    /* 0x2c */ f32 mNear;
    /* 0x30 */ f32 mFar;
    /* 0x34 */ f32 mFovy;
    /* 0x38 */ f32 mAspect;
    /* 0x3c */ f32 mTop;
    /* 0x40 */ f32 mBottom;
    /* 0x44 */ f32 mLeft;
    /* 0x48 */ f32 mRight;
};
KSYS_CHECK_SIZE_NX150(LightPrePass::LightInfo, 0x4c);

}  // namespace agl::lght
