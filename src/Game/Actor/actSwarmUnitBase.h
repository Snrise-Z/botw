#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Resource/resModelTextureBinding.h"
#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/System/VFRValue.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
class ModelAnimation;
}  // namespace gsys

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// A single unit (one sub-model) of a swarm.
class SwarmUnitBase {
    SEAD_RTTI_BASE(SwarmUnitBase)
public:
    virtual ~SwarmUnitBase();

    /// Creates the model animation that plays the sub-models' animations. When @a flag is set the
    /// animation resources are loaded from the actor's AddRes list; otherwise the model resources
    /// that have already been loaded are reused. Returns whether the animation was created.
    bool createAnimation(sead::Heap* heap, bool flag);

    /// The unit's local transform within the swarm; its translation is the unit's position.
    /* 0x08 */ sead::Matrix34f mLocalMtx;
    /// The unit's local position, which is smoothed towards its target position.
    /* 0x38 */ ksys::VFRVec3f mPos;
    /// How fast mPos follows its target position, as a lerp factor.
    /* 0x5c */ f32 mSubAccRate{};
    /* 0x60 */ sead::Vector3f _60;
    /* 0x6c */ u8 _6c[0xc];
    /// The model the unit drives.
    /* 0x78 */ gsys::Model* mModel = nullptr;
    /// The number of loaded entries of mModelResources.
    /* 0x80 */ s32 mNumModelResources = 0;
    /// The model resources the unit has loaded, one per sub-model.
    /* 0x88 */ sead::Buffer<ksys::res::ResDerived> mModelResources;
    /// Texture bindings that tie the loaded model resources' textures together.
    /* 0x98 */ sead::Buffer<ksys::res::ModelTextureBinding> mTextureBindings;
    /// The animation that plays the sub-models' animations, created from mModelResources.
    /* 0xa8 */ gsys::ModelAnimation* mAnimation = nullptr;
    /// The actor whose sub-models the unit drives.
    /* 0xb0 */ ksys::act::Actor* mActor = nullptr;
    /* 0xb8 */ u16 _b8 = 0;
    /* 0xba */ u8 _ba[2];
    /* 0xbc */ f32 _bc = 1.0f;
    /* 0xc0 */ void* _c0 = nullptr;
    /* 0xc8 */ s32 _c8 = 0;
    /* 0xcc */ u8 _cc[4];
    /* 0xd0 */ s32 _d0 = 0;
};
KSYS_CHECK_SIZE_NX150(SwarmUnitBase, 0xd8);

}  // namespace uking::act
