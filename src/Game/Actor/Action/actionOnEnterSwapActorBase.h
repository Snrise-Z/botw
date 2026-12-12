#pragma once

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionFork.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class OnEnterSwapActorBase : public Fork {
    SEAD_RTTI_OVERRIDE(OnEnterSwapActorBase, Fork)
public:
    explicit OnEnterSwapActorBase(const InitArg& arg);
    ~OnEnterSwapActorBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Fills the name of the actor to swap in. Subclasses that override this must return true.
    virtual bool getSwapActorName(sead::FixedSafeString<64>* name) const;

    // static_param at offset 0x30
    const bool* mOnGroundPos_s{};
    // 0x38
    ksys::act::BaseProcLink mSwapActorLink;
    // 0x48
    sead::Matrix34f mSwapActorMtx;
};
KSYS_CHECK_SIZE_NX150(OnEnterSwapActorBase, 0x78);

}  // namespace uking::action
