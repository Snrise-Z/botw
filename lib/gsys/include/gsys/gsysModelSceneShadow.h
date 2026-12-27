#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <environment/aglEnvObj.h>
#include <environment/aglLight.h>
#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadPlane3.h>
#include <math/seadQuat.h>
#include <math/seadSphere.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterIO.h>
#include <utility/aglParameterObj.h>

#include <sdw/aglShadowPrePass.h>
#include <sdw/aglStaticDepthShadow.h>
#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglDepthShadow.h"
#include "KingSystem/Graphics/aglProjectionShadow.h"
#include "KingSystem/Graphics/aglSSAO.h"
#include "KingSystem/Graphics/aglShadowMask.h"
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneComponent.h"

namespace sead {
class Heap;
class WorkerMgr;
}  // namespace sead

namespace agl {
class DrawContext;
}

namespace agl::env {
class EnvObjMgr;
}

namespace gsys {

class MaskedLight;
class ModelRenderQueue;
class ModelRenderContext;
class ModelSceneConfig;
class ModelSceneContext;
class ModelSceneEnv;
class RenderBufferContext;

/// Number of cascade parameters shared by every model scene shadow. Defined by the model scene
/// system.
extern s32 sModelSceneShadowCascadeParamNum;

/// The component that owns the scene's shadows.
class ModelSceneShadow : public ModelSceneComponent, public agl::utl::IParameterIO {
public:
    /// Maximum number of masked light shadows the scene can hold.
    static constexpr s32 cMaskedLightShadowNum = 14;

    /// One entry of the per-cascade work table. The payload is set up by DepthShadowInfo's
    /// initialization; the pointers are unnamed until that function is decompiled.
    struct CascadeParam {
        u32 mType = 3;          // 0x00
        void* mPtr0 = nullptr;  // 0x08
        void* mPtr1 = nullptr;  // 0x10
        void* mPtr2 = nullptr;  // 0x18
        bool mEnabled = false;  // 0x20
    };
    KSYS_CHECK_SIZE_NX150(CascadeParam, 0x28);

    /// One depth shadow clip plane.
    struct ClipPlane {
        sead::Plane3f mPlane = sead::Plane3f(sead::Vector3f::ey, 0.0f);  // 0x00
        bool mEnabled = false;                                           // 0x10
    };
    KSYS_CHECK_SIZE_NX150(ClipPlane, 0x14);

    /// The dynamic depth shadows of the scene and the cameras and projections they need.
    class DepthShadowInfo : public agl::utl::IParameterObj {
    public:
        /// The cascade count the depth shadows are created with when cascading is enabled.
        static constexpr s32 cMaxCascadeNum = 4;

        void
        initialize(int cascade_num, const ModelSceneConfig* config, ModelSceneShadow* shadow,
                   void (ModelSceneShadow::*callback)(const agl::sdw::DepthShadow::CallbackArg&)
                       const,
                   sead::Heap* heap);
        ~DepthShadowInfo();

        s32 getCascadeNum() const { return mCascadeNum; }
        agl::sdw::DepthShadow* getDepthShadows() const { return mDepthShadows; }
        /// The depth shadow at @a index; an out-of-range index selects the first one.
        agl::sdw::DepthShadow& getDepthShadow(s32 index) const {
            return static_cast<u32>(index) < static_cast<u32>(mCascadeNum) ? mDepthShadows[index] :
                                                                             *mDepthShadows;
        }

    private:
        friend class ModelSceneShadow;

        s32 mCascadeNum;                       // 0x30
        agl::sdw::DepthShadow* mDepthShadows;  // 0x38
        /// The number of cameras of one shadow cascade.
        s32 mCameraNum;  // 0x40
        /// The number of cascades the cameras are spread over.
        s32 mCameraCascadeNum;         // 0x44
        sead::DirectCamera* mCameras;  // 0x48
        /// The number of projections of one shadow cascade.
        s32 mProjectionNum;  // 0x50
        /// The number of cascades the projections are spread over.
        s32 mProjectionCascadeNum;             // 0x54
        sead::DirectProjection* mProjections;  // 0x58
        /// The name of the light the shadow belongs to.
        agl::utl::Parameter<sead::FixedSafeString<32>> mLightName;  // 0x60
        /// The type of the light the shadow belongs to.
        agl::utl::Parameter<sead::FixedSafeString<32>> mLightType;  // 0xb0
        /// The light the shadow belongs to, resolved from mLightName and mLightType.
        agl::env::EnvObj* mLight;  // 0x100
    };
    KSYS_CHECK_SIZE_NX150(DepthShadowInfo, 0x108);

    /// The depth shadows, cameras and projections of one masked light.
    class MaskedLightShadow {
    public:
        void
        initialize(int count, ModelSceneShadow* shadow,
                   void (ModelSceneShadow::*callback)(const agl::sdw::DepthShadow::CallbackArg&)
                       const,
                   sead::Heap* heap);
        ~MaskedLightShadow();

        /// The depth shadow of the cascade at @a index; an out-of-range index selects the first
        /// one.
        agl::sdw::DepthShadow& getDepthShadow(s32 index) const {
            return static_cast<u32>(index) < static_cast<u32>(mDepthShadowCount) ?
                       mDepthShadows[index] :
                       *mDepthShadows;
        }
        /// The camera of the cascade at @a index; an out-of-range index selects the first one.
        sead::DirectCamera& getCamera(s32 index) const {
            return static_cast<u32>(index) < static_cast<u32>(mCameraCount) ? mCameras[index] :
                                                                              *mCameras;
        }
        /// The projection of the cascade at @a index; an out-of-range index selects the first
        /// one.
        sead::DirectProjection& getProjection(s32 index) const {
            return static_cast<u32>(index) < static_cast<u32>(mProjectionCount) ?
                       mProjections[index] :
                       *mProjections;
        }

    private:
        friend class ModelSceneShadow;

        s32 mDepthShadowCount = 0;                       // 0x00
        agl::sdw::DepthShadow* mDepthShadows = nullptr;  // 0x08
        s32 mCameraCount = 0;                            // 0x10
        sead::DirectCamera* mCameras = nullptr;          // 0x18
        s32 mProjectionCount = 0;                        // 0x20
        sead::DirectProjection* mProjections = nullptr;  // 0x28
        /// The light that currently owns this shadow; set by enableMaskedLightShadow().
        const MaskedLight* mLight = nullptr;  // 0x30
        /// Whether the light view matrix of mLight is overridden by the fields below.
        bool mIsLightViewOverride = false;                       // 0x38
        sead::Vector3f mLightViewTrans = sead::Vector3f::zero;   // 0x3c
        sead::Vector3f mLightViewRotate = sead::Vector3f::zero;  // 0x48
        /// Whether the light projection of mLight is overridden by the fields below.
        bool mIsLightProjOverride = false;  // 0x54
        f32 mLightProjNear = 1.0f;          // 0x58
        f32 mLightProjFar = 100.0f;         // 0x5c
        f32 mLightProjAspect = 1.0f;        // 0x60
        f32 mLightProjFovy = 0.7f;          // 0x64
    };
    KSYS_CHECK_SIZE_NX150(MaskedLightShadow, 0x68);

    /// The shadow density settings of one projection shadow.
    class ProjectionShadowInfo {
    public:
        f32 getDensity(s32 type) const;

    private:
        friend class ModelSceneShadow;

        agl::sdw::ProjectionShadow mProjectionShadow;                // 0x000
        void* mpUserData = nullptr;                                  // 0x500
        agl::utl::Parameter<sead::FixedSafeString<32>> mProjName;    // 0x508
        agl::utl::Parameter<float> mDensity;                         // 0x558
        agl::utl::Parameter<float> mDensityDrc;                      // 0x578
        agl::utl::Parameter<bool> mUseDensityDrc;                    // 0x598
        sead::Matrix34f mMatrix = sead::Matrix34f::ident;            // 0x5b8
        sead::Matrix34f mProjectionMatrix = sead::Matrix34f::ident;  // 0x5e8
        sead::Quatf mRotation = sead::Quatf::unit;                   // 0x618
        sead::Vector3f mDirection = sead::Vector3f::ez;              // 0x628
        f32 mNormalDensityScale = 1.0f;                              // 0x634
        f32 mProjectionDensityScale = 1.0f;                          // 0x638
        f32 mDrcDensityScale = 1.0f;                                 // 0x63c
        u16 mFlags = 0x100;                                          // 0x640, default options
        u8 _642[0x648 - 0x642];                                      // 0x642
        agl::utl::DebugTexturePage mDebugTexturePage;                // 0x648
    };
    KSYS_CHECK_SIZE_NX150(ProjectionShadowInfo, 0x888);

    ModelSceneShadow();
    ~ModelSceneShadow() override;

    void initialize(int cascade_num, agl::env::EnvObjMgr* env_obj_mgr, const ModelSceneEnv* env,
                    sead::Heap* heap, sead::Heap* heap2);
    void reset();

    /// Calculates the GPU work of the scene's background shadows.
    void calcGPUDrawBackGround(ModelSceneContext* context) const;
    /// Draws the static depth shadow of \a context.
    void drawStaticDepthShadow(agl::DrawContext* draw_context, ModelSceneContext* context) const;

    /// Updates the depth shadows and the shadow map contents of the scene.
    void calc(sead::WorkerMgr* worker);
    void calcView(ModelSceneContext* context);
    void calcViewMaskedLightShadow(ModelSceneContext* context);
    void calcViewGPU(const ModelSceneContext& context) override;

    /// Binds @a light to and releases it from a free masked light shadow, so its shadow map is
    /// drawn while the model scene shadow of the light's context is calculated.
    bool enableMaskedLightShadow(const MaskedLight* light);
    bool disableMaskedLightShadow(const MaskedLight* light);
    /// True if @a light currently owns one of the scene's masked light shadows.
    bool isEnableMaskedLightShadow(const MaskedLight* light) const;

    /// True if the scene draws the shadow pre-pass.
    bool isShadowPrePassEnabled() const;
    /// True if the scene draws ambient occlusion.
    bool isSSAOEnabled() const;

    /// True if the scene has dynamic depth shadows to draw.
    bool isDepthShadowEnabled() const;
    /// Draws the dynamic depth shadow of @a context.
    void drawDepthShadow(agl::DrawContext* draw_context, ModelSceneContext* context) const;
    /// Draws the ambient occlusion of @a context.
    void drawSSAO(agl::DrawContext* draw_context, ModelSceneContext* context,
                  const RenderBufferContext& buffer_context) const;
    void releaseSSAO(ModelSceneContext* context) const;
    /// Draws the shadow pre-pass of @a context.
    void drawShadowPrePass(agl::DrawContext* draw_context, ModelSceneContext* context,
                           const RenderBufferContext& buffer_context) const;
    void releaseShadowPrePass(ModelSceneContext* context) const;
    /// Draws the shadow mask of @a context.
    void drawShadowMask(agl::DrawContext* draw_context, ModelSceneContext* context,
                        const RenderBufferContext& buffer_context) const;
    /// Releases the depth shadow textures of @a context; @a param also releases the reduced shadow
    /// maps.
    void releaseDepthShadow(agl::DrawContext* draw_context, const ModelRenderContext& context,
                            bool param) const;

    /// Checks whether the bound of \a view_index is inside one of the depth shadow cascades, and
    /// expands the cascade bounds accordingly. Returns the cascades the bound is inside of.
    int checkInsideAndUpdateBounding(int view_index, const sead::Sphere<sead::Vector3f>& bound,
                                     int lod, float distance, u32 cascade);
    int checkInsideAndUpdateBounding(int view_index, const sead::BoundBox3f& bound, int lod,
                                     float distance, u32 cascade);

    void depthShadowCallback_(const agl::sdw::DepthShadow::CallbackArg& arg) const;

private:
    friend class VfxDrawProcedural;
    friend class ModelScene;
    friend class ModelSceneFx;

    /// Bits of mFlags.
    enum Flag : u16 {
        /// initialize() created the static depth shadow; calcView() then calculates it.
        Flag_StaticDepthShadowCreated = 1 << 0,
        /// The cameras of the views are read from the layer's render camera instead of its debug
        /// camera.
        Flag_UseRenderCamera = 1 << 3,
        /// The scene enables the static depth shadow even when its own flag is cleared.
        Flag_StaticDepthShadowEnabled = 1 << 10,
    };

    /// The masked light shadow at @a index; an out-of-range index selects the first one.
    MaskedLightShadow& getMaskedLightShadow(s32 index) const {
        return static_cast<u32>(index) < static_cast<u32>(mMaskedLightShadowNum) ?
                   mMaskedLightShadows[index] :
                   mMaskedLightShadows[0];
    }
    /// The extra clip plane at @a index; an out-of-range index selects the first one.
    ClipPlane& getClipPlane(s32 index) const {
        return static_cast<u32>(index) < static_cast<u32>(mClipPlaneNum) ? mClipPlanes[index] :
                                                                           mClipPlanes[0];
    }

    /// Expands the bounds of the static depth shadow so that they contain \a min and \a max.
    void expandStaticDepthShadowBounds_(const sead::Vector3f& min, const sead::Vector3f& max) {
        if (mStaticDepthShadowBounds.mMin.x > min.x)
            mStaticDepthShadowBounds.mMin.x = min.x;
        if (mStaticDepthShadowBounds.mMin.y > min.y)
            mStaticDepthShadowBounds.mMin.y = min.y;
        if (mStaticDepthShadowBounds.mMin.z > min.z)
            mStaticDepthShadowBounds.mMin.z = min.z;
        if (mStaticDepthShadowBounds.mMax.x < max.x)
            mStaticDepthShadowBounds.mMax.x = max.x;
        if (mStaticDepthShadowBounds.mMax.y < max.y)
            mStaticDepthShadowBounds.mMax.y = max.y;
        if (mStaticDepthShadowBounds.mMax.z < max.z)
            mStaticDepthShadowBounds.mMax.z = max.z;
    }

    void calcViewStaticDepthShadow_(ModelSceneContext* context);
    void updateDepthShadowMatrix_(agl::sdw::DepthShadow* depth_shadow, int index,
                                  const sead::UnsafeArray<ModelRenderQueue, 5>& queues, bool param,
                                  const sead::Matrix34f& view_matrix,
                                  const sead::Matrix44f& projection_matrix);

    agl::env::EnvObjMgr* mEnvObjMgr;          // 0x420
    agl::sdw::SSAO* mSSAO;                    // 0x428
    agl::sdw::ShadowMask* mShadowMask;        // 0x430
    agl::sdw::ShadowPrePass* mShadowPrePass;  // 0x438
    u32 _440;                                 // 0x440
    /// Layout flags; see Flag.
    u16 mFlags;                                      // 0x444
    u16 _446;                                        // 0x446
    const ModelSceneEnv* mEnv;                       // 0x448
    DepthShadowInfo mDepthShadowInfo;                // 0x450
    u32 mDepthShadowCascadeMask;                     // 0x558
    u32 _55c;                                        // 0x55c
    s32 mCascadeParamNum;                            // 0x560
    CascadeParam* mCascadeParams;                    // 0x568
    agl::sdw::StaticDepthShadow mStaticDepthShadow;  // 0x570
    /// The bounds of the shadow casters the static depth shadow covers.
    sead::BoundBox3f mStaticDepthShadowBounds;  // 0x14b8
    /// The parameter object and the light name of the static depth shadow.
    agl::utl::IParameterObj mStaticDepthShadowParamObj;                          // 0x14d0
    agl::utl::Parameter<sead::FixedSafeString<32>> mStaticDepthShadowLightName;  // 0x1500
    /// The light the static depth shadow belongs to, resolved from its name.
    const agl::env::DirectionalLight* mStaticDepthShadowLight;  // 0x1550
    agl::utl::DebugTexturePage mStaticDepthShadowTexturePage;   // 0x1558
    s32 mProjectionShadowNum;                                   // 0x1798
    ProjectionShadowInfo* mProjectionShadows;                   // 0x17a0
    s32 mMaskedLightShadowNum;                                  // 0x17a8
    MaskedLightShadow* mMaskedLightShadows;                     // 0x17b0
    s32 mClipPlaneNum;                                          // 0x17b8
    ClipPlane* mClipPlanes;                                     // 0x17c0
};

}  // namespace gsys
