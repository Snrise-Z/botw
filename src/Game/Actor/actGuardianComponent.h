#pragma once

#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actGuardianComponentDamageCallback.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class ContactPointInfo;
}

namespace uking::act {

class GuardianLeggedMoveController;
class GuardianPart;

/// Actor representing a detachable part of a Guardian.
class GuardianComponent : public DynamicActor {
    SEAD_RTTI_OVERRIDE(GuardianComponent, DynamicActor)

public:
    using DynamicActor::PrepareArg;

    explicit GuardianComponent(const CreateArg& arg);
    ~GuardianComponent() override;

    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;
    void preDelete2_(const PreDeleteArg& arg) override;
    bool canWakeUp_() override;

    /// Borrowed only for the current job, while placing the leg at its parent.
    GuardianLeggedMoveController* getParentMoveController() const;

private:
    enum class PartType : s32 {
        Invalid = -1,
        Cannon = 0,
        WeakPoint = 1,
        Leg = 2,
        BrokenLeg = 3,
        Propeller = 4,
    };

    /* 0xb90 */ ksys::act::BaseProcLink mParentLink;
    /* 0xba0 */ PartType mPartType = PartType::Invalid;
    /* 0xba8 */ GuardianPart* mPart{};
    /* 0xbb0 */ ksys::phys::ContactPointInfo* mGroundContact{};
    /* 0xbb8 */ GuardianComponentDamageCallback mDamageCallback;
    /* 0xbe8 */ u32 mFlags{};
};
KSYS_CHECK_SIZE_NX150(GuardianComponent, 0xbf0);

}  // namespace uking::act
