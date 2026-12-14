#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>

#include "KingSystem/Graphics/aglDepthShadow.h"
#include "gsys/gsysModelSceneComponent.h"

namespace gsys {

/// The component that owns the scene's shadows.
class ModelSceneShadow : public ModelSceneComponent {
public:
    /// The depth shadow, camera and projection data of one masked light.
    class MaskedLightShadow {
    public:
        void
        initialize(int count, ModelSceneShadow* shadow,
                   void (ModelSceneShadow::*callback)(const agl::sdw::DepthShadow::CallbackArg&)
                       const,
                   sead::Heap* heap);
        ~MaskedLightShadow();

    private:
        s32 mDepthShadowCount;                 // 0x00
        agl::sdw::DepthShadow* mDepthShadows;  // 0x08
        s32 mCameraCount;                      // 0x10
        sead::DirectCamera* mCameras;          // 0x18
        s32 mProjectionCount;                  // 0x20
        sead::DirectProjection* mProjections;  // 0x28
        u8 _30[0x68 - 0x30];                   // 0x30
    };

    /// The shadow density settings of one kind of shadow.
    class ProjectionShadowInfo {
    public:
        f32 getDensity(s32 type) const;

    private:
        /// One projection's parameters.
        struct Projection {
            u8 _00[0x18];  // 0x00
            f32 mDensity;  // 0x18
            u32 _1c;       // 0x1c
        };

        u8 _000[0x558];                // 0x000
        Projection mNormalProjection;  // 0x558
        Projection mProjectionShadow;  // 0x578
        u8 _598[0x5b0 - 0x598];        // 0x598
        bool mProjectionShadowValid;   // 0x5b0
        u8 _5b1[0x634 - 0x5b1];        // 0x5b1
        f32 mNormalDensityScale;       // 0x634
        f32 mProjectionDensityScale;   // 0x638
    };
};

}  // namespace gsys
