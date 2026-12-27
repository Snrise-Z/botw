#pragma once

#include "Game/Actor/actGiantGuardWeakPointPart.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class GiantGuardWeakPoint : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GiantGuardWeakPoint, ksys::act::ai::Behavior)
public:
    explicit GiantGuardWeakPoint(const InitArg& arg);
    ~GiantGuardWeakPoint() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    bool isPlayerCameraAimingAtActor() const;

    /* 0x28 */ const s32* mTargetBone{};
    /* 0x30 */ const s32* mDelayTime{};
    /* 0x38 */ const s32* mWeakPointArmorIdx{};
    /* 0x40 */ const f32* mGuardAngleRange{};
    /* 0x48 */ const f32* mRestLifeRate{};
    /* 0x50 */ sead::SafeString mGuardStartAS;
    /* 0x60 */ sead::SafeString mGuardLoopAS;
    /* 0x70 */ sead::SafeString mGuardEndAS;
    /* 0x80 */ sead::SafeString mGuardTgName;
    /* 0x90 */ sead::SafeString mPartialBoneName;
    /// Address of the AI tree variable, not the bone unit itself.
    /* 0xa0 */ void* mGiantPartBoneUnitSlot{};
    /* 0xa8 */ act::GiantGuardWeakPointPart mPart;
    /* 0x128 */ ksys::Timer mDelayTimer{0.0f, 0.0f};
    /* 0x134 */ bool mIsStalFullBody{};
    /* 0x135 */ bool mHasLeftArm{};
    /// Slot retained only after acquiring a reference to the shared unit.
    /* 0x138 */ void* mAcquiredUnitSlot{};
};
KSYS_CHECK_SIZE_NX150(GiantGuardWeakPoint, 0x140);

}  // namespace uking::behavior
