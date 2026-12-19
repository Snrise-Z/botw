#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"
#include "environment/aglEnvObj.h"
#include "utility/aglParameter.h"

namespace agl {
class DrawContext;
class RenderBuffer;
}  // namespace agl

namespace sead {
class Heap;
class Viewport;
namespace hostio {
class Context;
class PropertyEvent;
}  // namespace hostio
}  // namespace sead

namespace agl::fx {

class OccludedEffectMgr;
class OcclusionRenderer;

/// Base class of the occluded effects (Ofx) managed by OccludedEffectMgr.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the interface the decompiled callers need. The virtual functions are
/// listed in the same order as the original so that virtual calls land on the right slots.
class OfxBase : public agl::env::EnvObj {
public:
    struct CreateArg;
    struct Context;
    struct UpdateViewGPUArg;

    /// Base class of the effect presets.
    class PresetBase : public agl::env::EnvObj {
    public:
        /// The arguments used to create a preset.
        struct CreateArg {
            s32 mNumViews;  // 0x00
        };

        PresetBase();

        SEAD_RTTI_BASE(OfxBase::PresetBase)

        void initialize(s32 index, sead::Heap* heap) override;

        /// Returns the EnvObj type id of the preset.
        virtual s32 getTypeID() const = 0;
        /// Creates the preset's elements from the given arguments.
        virtual void initializeOfxImpl_(const CreateArg& arg, sead::Heap* heap) = 0;

    protected:
        agl::utl::Parameter<sead::Vector3f> mPosition;               // 0x110
        agl::utl::Parameter<f32> mRadius;                            // 0x138
        agl::utl::Parameter<f32> mCoreRadius;                        // 0x158
        agl::utl::Parameter<f32> mVerticesBias;                      // 0x178
        agl::utl::Parameter<f32> mDepthOffset;                       // 0x198
        agl::utl::Parameter<sead::Vector2f> mScrEdgeSize;            // 0x1b8
        agl::utl::Parameter<sead::Vector3f> mDirection;              // 0x1d8
        agl::utl::Parameter<bool> mPseudoOccl;                       // 0x200
        agl::utl::Parameter<sead::FixedSafeString<32>> mPresetName;  // 0x220
        agl::utl::Parameter<bool> mIsFixPosX;                        // 0x270
        agl::utl::Parameter<bool> mIsFixPosY;                        // 0x290
        agl::utl::Parameter<bool> mIsFixPosZ;                        // 0x2b0
        OccludedEffectMgr* mpMgr;                                    // 0x2d0
        u8 _2d8;                                                     // 0x2d8
        s32 _2dc;                                                    // 0x2dc
        u8 _2e0;                                                     // 0x2e0
        s32 _2e4;                                                    // 0x2e4
    };
    KSYS_CHECK_SIZE_NX150(PresetBase, 0x2e8);

    void setEnable(bool enable);
    void loadPresetByIndex(int index, bool force);

    /// Returns the EnvObj type id of the effect.
    virtual s32 getTypeID() const = 0;
    /// Draws the debug representation of the effect, consuming mDrawFlags bit 0x80.
    virtual void drawDebugOfx(agl::DrawContext* context, s32 index) const;
    /// The occlusion rate of one view, from the effect's occlusion renderer.
    virtual f32 getOcclusionRate(s32 index) const;
    /// The host-io name that identifies this effect instance.
    virtual const sead::SafeString& getOfxName() const;
    /// The host-io label that identifies this effect instance.
    virtual const sead::SafeString& getOfxLabel() const;
    /// Initializes one preset instance from a preset's create arguments.
    virtual void initializePreset(PresetBase* preset, const PresetBase::CreateArg& arg, s32 index,
                                  sead::Heap* heap);
    /// Creates the effect's implementation resources from the given arguments.
    virtual void initializeImpl_(const CreateArg& arg, sead::Heap* heap) = 0;
    /// Advances the effect's CPU-side simulation by one frame.
    virtual void updateImpl_() = 0;
    /// Computes one view's context (visibility, occlusion and screen-space state).
    virtual void calcContextImpl_(s32 index, const Context& context,
                                  const UpdateViewGPUArg& arg) = 0;
    /// Uploads the effect's GPU state once per frame.
    virtual void updateGPUImpl_() = 0;
    /// Uploads the effect's per-view GPU state.
    virtual void updateViewGPUImpl_(s32 index, const Context& context,
                                    const UpdateViewGPUArg& arg) = 0;
    /// Draws the effect's geometry for one view.
    virtual void drawImpl_(agl::DrawContext* context, s32 index, const agl::RenderBuffer& buffer,
                           const sead::Viewport& viewport, const Context& ctx,
                           const OcclusionRenderer& occlusion_renderer) const = 0;
    /// Draws the debug representation of the effect for one view.
    virtual void drawDebugImpl_(agl::DrawContext* context, s32 index, const Context& ctx) const = 0;
    /// Adds the effect to the host-io tree.
    virtual void genMessageImpl_(sead::hostio::Context* context);
    /// Handles a host-io property event for the effect.
    virtual void listenPropertyEventImpl_(const sead::hostio::PropertyEvent* event);

private:
    // The effect's instance state (elements, preset data and renderer state) is not modelled yet;
    // it occupies everything between the EnvObj base and mDrawFlags.
    alignas(8) u8 mInstanceData[0xcc8 - 0x110];  // 0x110

public:
    /// State flags; bit 0x80 requests that drawDebugOfx run for the current frame.
    u16 mDrawFlags;  // 0xcc8
};

}  // namespace agl::fx
