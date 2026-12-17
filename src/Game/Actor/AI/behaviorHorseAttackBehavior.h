#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysModelAccessKey.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

/// Controls the horse's attack rigid body: it binds the body to an ankle, the head or the rider's
/// attachment bone depending on the animation sequence that is playing, and configures the attack
/// sensor and its contact layer.
class HorseAttackBehavior : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(HorseAttackBehavior, ksys::act::ai::Behavior)
public:
    explicit HorseAttackBehavior(const InitArg& arg);
    ~HorseAttackBehavior() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /// Where the attack rigid body is bound while an attack sequence is playing.
    enum class AttachPoint {
        None = 0,
        Ankles = 1,
        RiderAttachBone = 2,
        Head = 3,
    };

    // static_param
    /* 0x28 */ const f32* mChargeAttackOffsetY_s{};
    // static_param
    /* 0x30 */ const bool* mIsRemovedAllAtkCollision_s{};
    // static_param
    /* 0x38 */ sead::SafeString mAtkCollisionName;
    /* 0x48 */ gsys::BoneAccessKeyEx mAnkleLKey;
    /* 0x80 */ gsys::BoneAccessKeyEx mAnkleRKey;
    /* 0xb8 */ gsys::BoneAccessKeyEx mHeadKey;
    /* 0xf0 */ gsys::BoneAccessKeyEx mRiderAttachBoneKey;
    /* 0x128 */ AttachPoint mAttachPoint{AttachPoint::None};
};
KSYS_CHECK_SIZE_NX150(HorseAttackBehavior, 0x130);

}  // namespace uking::behavior
