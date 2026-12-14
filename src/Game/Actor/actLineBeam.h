#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>
#include "Game/Actor/actBeamBase.h"
#include "KingSystem/Physics/physMaterialMask.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}
namespace ksys::phys {
class CapsuleRigidBody;
}

namespace uking::act {

class LineBeam : public BeamBase {
    SEAD_RTTI_OVERRIDE(LineBeam, BeamBase)
public:
    explicit LineBeam(const CreateArg& arg);
    ~LineBeam() override;

    static LineBeam* construct(const CreateArg& arg, sead::Heap* heap);

    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;
    void enterCalcSetup() override;
    void onEnterCalcInit() override;
    void preCalc() override;
    void postCalc() override;
    bool handleActorMessage(const ksys::Message* message) override;
    void updateFromSource() override;
    void getStartPos(sead::Vector3f* out) override;
    void resetLength() override;

    /// Updates the beam's length and ray casts against the enabled contact layers.
    void updateLengthAndRaycast();
    /// Updates the hit effect's transform from the current hit information.
    void updateHitEffect();
    /// Sets the beam's direction.
    void setDirection(const sead::Vector3f& dir);
    /// Ray casts from @a start to @a end. Optionally writes the hit position, the hit normal, the
    /// hit material and acquires the hit actor into @a accessor.
    bool raycastEntityLayersWithHitActor(const sead::Vector3f& start, const sead::Vector3f& end,
                                         sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                                         ksys::phys::MaterialMask* material_mask,
                                         ksys::act::ActorLinkConstDataAccess* accessor);
    /// Fades the current hit effect and plays the effect for @a idx (or -1 to only fade).
    void changeHitEffect(s32 idx);

    /* 0xc88 */ sead::CriticalSection mCS;
    /* 0xcc8 */ sead::Vector3f mDirection = sead::Vector3f::zero;
    /* 0xcd8 */ xlink2::HandleELink mHitEffectELink;
    /* 0xce8 */ xlink2::HandleSLink mHitEffectSLink;
    /* 0xcf8 */ ksys::phys::MaterialMask mHitMaterialMask;
    /* 0xd10 */ f32 mLengthCurrent = 0.0f;
    /* 0xd14 */ f32 mTargetLength = 50.0f;
    /* 0xd18 */ s32 mLengthFrames = -1;
    /* 0xd1c */ sead::Vector3f mStartPos;
    /* 0xd28 */ ksys::phys::CapsuleRigidBody* mBeamBody = nullptr;
    /* 0xd30 */ bool mHasHit = false;
    /* 0xd34 */ sead::Vector3f mHitNormal;
    /* 0xd40 */ s32 mHitEffectIdx = -1;
    /* 0xd48 */ ksys::act::BaseProcLink mHitActorLink;
};
KSYS_CHECK_SIZE_NX150(LineBeam, 0xd58);

}  // namespace uking::act
