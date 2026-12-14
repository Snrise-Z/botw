#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>

#include <gsys/gsysModelRenderStatistics.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class FrameBuffer;
class Heap;
class Projection;
class Viewport;
}  // namespace sead

namespace agl {
class DrawContext;
class RenderBuffer;
class TextureSampler;
}  // namespace agl

namespace gsys {

class ModelRenderCache;
class ModelRenderQueue;
class ShaderContext;

namespace ModelEnum {
enum class ShaderAssignType;
enum class PolygonOffsetType;
}  // namespace ModelEnum

}  // namespace gsys

namespace agl::cull {

/// The view frustum computed for a camera.
///
/// This class is part of the agl library. It is declared here (instead of in lib/agl) because
/// lib/agl is a read-only submodule and the class is embedded in ModelRenderContext::View. Only
/// the members that the decompiled ModelRenderContext code touches are modelled.
class ViewFrustumCulling {
public:
    ViewFrustumCulling();

    void update(const sead::Matrix34f& view, const sead::Projection& projection);
    void update(const sead::Matrix34f& view);

    // The members are public because this is only a partial model of the agl type.
    sead::Matrix34f mViewMatrix;           // 0x000
    sead::Matrix34f mInvViewMatrix;        // 0x030
    sead::Matrix44f mProjectionMatrix;     // 0x060 (stored by update)
    sead::Matrix44f mInvProjectionMatrix;  // 0x0a0
    u8 _e0[0x0c4];                         // 0x0e0
    sead::Vector4f mPlanes[6];             // 0x1a4
    u8 _204[0x18];                         // 0x204
    sead::Vector3f mMin;                   // 0x21c
    sead::Vector3f mMax;                   // 0x228
    bool mIsOrthographic;                  // 0x234
    u8 _235[0x0b];                         // 0x235
};
KSYS_CHECK_SIZE_NX150(ViewFrustumCulling, 0x240);

}  // namespace agl::cull

namespace gsys {

/// A model rendering context shared by all models drawn for a camera.
class ModelRenderContext {
public:
    /// The parameters needed to create a ModelRenderContext.
    struct CreateArg {
        CreateArg();

        s32 mNumContexts;  // 0x00
        s32 mNumViews;     // 0x04
    };
    KSYS_CHECK_SIZE_NX150(CreateArg, 0x08);

    /// The type of a texture that is passed to a shader for a single pass.
    enum class PassTextureType;

    /// Parameters for a single pass draw.
    struct DrawArg : public sead::SafeStringBase<char> {
        DrawArg(const sead::SafeStringBase<char>& name, const ModelRenderQueue& queue,
                const sead::BitFlag<u32>& mask, u32 a, ModelEnum::ShaderAssignType assign_type,
                int pass_view_proj_index, u32 b, u32 c);
        DrawArg(const sead::SafeStringBase<char>& name, const ModelRenderQueue& queue,
                const sead::BitFlag<u32>& mask, ModelEnum::ShaderAssignType assign_type,
                int pass_view_proj_index, u32 b, u32 c);

        const ModelRenderQueue* mQueue;                 // 0x10
        sead::BitFlag<u32> mMask;                       // 0x18
        u32 mFlags;                                     // 0x1c
        ModelEnum::ShaderAssignType mShaderAssignType;  // 0x20
        int mPassViewProjIndex;                         // 0x24
        u32 mPassTextureType;                           // 0x28
        u32 _2c;                                        // 0x2c
        u32 mRenderOption;                              // 0x30
        u32 mRenderViewOption;                          // 0x34
        u32 mDrawObjIndex;                              // 0x38
        u32 _3c;                                        // 0x3c
        u32 _40;                                        // 0x40
        u32 _44;                                        // 0x44
    };
    KSYS_CHECK_SIZE_NX150(DrawArg, 0x48);

    /// The argument passed to the model draw callback.
    struct CallbackArg {
        enum class Timing { BeforeDraw = 0, AfterDraw = 2 };

        CallbackArg(Timing timing);

        Timing mTiming;            // 0x00
        u32 _04;                   // 0x04
        ModelRenderCache* mCache;  // 0x08
        u64 _10;                   // 0x10
    };
    KSYS_CHECK_SIZE_NX150(CallbackArg, 0x18);

    ModelRenderContext();
    virtual ~ModelRenderContext();

    void clear();
    void initialize(const CreateArg& arg, sead::Heap* heap);

    void pushPassTexture(PassTextureType type, const agl::TextureSampler* sampler);
    void popPassTexture(PassTextureType type);

    void setPolygonOffset(ModelEnum::PolygonOffsetType type, f32 units, f32 factor);

    void calcView(int view_index, const sead::Matrix34f& view_matrix,
                  const sead::Projection& projection, const sead::Matrix34f& view_matrix2);

    void draw(agl::DrawContext* draw_context, const DrawArg& arg) const;

    void calcGPU(bool enable) const;

    void bindDefaultFrameBuffer(agl::DrawContext* draw_context, bool a) const;

private:
    /// The polygon offset values of a single offset type.
    struct PolygonOffset {
        f32 mFactor;  // 0x00
        f32 mUnits;   // 0x04
    };
    KSYS_CHECK_SIZE_NX150(PolygonOffset, 0x08);

    /// One entry of the plane data prepared for the GPU.
    struct Plane {
        sead::Vector4f mNormal;  // 0x00
        f32 mDistance;           // 0x10
        u8 _14[0x0c];            // 0x14
    };
    KSYS_CHECK_SIZE_NX150(Plane, 0x20);

    /// The per-view rendering state.
    struct View {
        sead::Matrix34f mViewMatrix;             // 0x000
        sead::Matrix34f mInvViewMatrix;          // 0x030
        agl::cull::ViewFrustumCulling mCulling;  // 0x060
        sead::Vector4f mFrustumMin;              // 0x2a0
        sead::Vector4f mFrustumMax;              // 0x2b0
        Plane mPlanes[6];                        // 0x2c0
        s32 mPlaneNum;                           // 0x380
        u32 mFrustumFlags;                       // 0x384
        u64 _388;                                // 0x388
        u8 mFrustumMode = 0;                     // 0x390
        u8 _391[0x0f];                           // 0x391
    };
    KSYS_CHECK_SIZE_NX150(View, 0x3a0);

    static constexpr s32 cNumPassTextureTypes = 43;
    static constexpr s32 cNumPolygonOffsetTypes = 8;

    u8 mViewIndex;                                                       // 0x08
    u8 mShaderAssignVariation;                                           // 0x09
    u8 mFlags;                                                           // 0x0a
    u8 _0b;                                                              // 0x0b
    u8 mDefaultPassTextureType;                                          // 0x0c
    u8 _0d[0x03];                                                        // 0x0d
    s32 mNumViews;                                                       // 0x10
    s32 _14;                                                             // 0x14
    View* mViews;                                                        // 0x18
    const agl::TextureSampler* mPassTextures[cNumPassTextureTypes];      // 0x20
    const agl::TextureSampler* mPrevPassTextures[cNumPassTextureTypes];  // 0x178
    PolygonOffset mPolygonOffsets[cNumPolygonOffsetTypes];               // 0x2d0
    ShaderContext* mShaderContext;                                       // 0x310
    agl::RenderBuffer* mRenderBuffer;                                    // 0x318
    sead::FrameBuffer* mFrameBuffer;                                     // 0x320
    sead::Viewport* mViewport;                                           // 0x328
    ModelRenderStatistics mStatistics;                                   // 0x330
    sead::Color4f mForceBlendColor;                                      // 0x34c
    f32 mLineWidth;                                                      // 0x35c
    f32 mPointSize;                                                      // 0x360
    u8 _364[0x04];                                                       // 0x364
    sead::AnyDelegate1<CallbackArg const&> mCallback;                    // 0x368
};
KSYS_CHECK_SIZE_NX150(ModelRenderContext, 0x388);

}  // namespace gsys
