#pragma once

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/AI/behaviorGuardFrontBarrierBase.h"

namespace uking::behavior {

/// Keeps a barrier's physics body and xlink effect aligned with the actor's pose.
class GuardFrontBarrier : public GuardFrontBarrierBase {
    SEAD_RTTI_OVERRIDE(GuardFrontBarrier, GuardFrontBarrierBase)
public:
    explicit GuardFrontBarrier(const InitArg& arg);
    ~GuardFrontBarrier() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    /// Copies the actor's matrix to @a mtx.
    virtual void calcBarrierMtx(sead::Matrix34f* mtx);

private:
    /* 0x78 */ sead::SafeString mTgtName;
};
KSYS_CHECK_SIZE_NX150(GuardFrontBarrier, 0x88);

}  // namespace uking::behavior
