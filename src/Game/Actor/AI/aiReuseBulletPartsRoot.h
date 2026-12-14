#pragma once

#include "Game/Actor/AI/aiMessageReceiverRepairParts.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ReuseBulletPartsRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ReuseBulletPartsRoot, ksys::act::ai::Ai)
public:
    explicit ReuseBulletPartsRoot(const InitArg& arg);
    ~ReuseBulletPartsRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Overridable hook that reports whether the actor is touching the ground.
    virtual bool checkGroundContact();

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Puts the actor to sleep if it can be reused, otherwise deletes it.
    ///
    /// Its body reads Actor::getDieInfo()/emitDisappearEffect(), which are not modelled in
    /// actActor.h yet, so the definition is postponed; callers still reference it as an undefined
    /// symbol.
    void disappearAndSleepOrDelete();

    /* 0x38 */ MessageReceiverRepairParts mRepairParts;
    /// Set when the repair-parts message is received; calc_ then makes the actor disappear.
    /* 0x88 */ bool mShouldDisappear = false;
};
KSYS_CHECK_SIZE_NX150(ReuseBulletPartsRoot, 0x90);

}  // namespace uking::ai
