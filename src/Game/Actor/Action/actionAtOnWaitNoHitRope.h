#pragma once

#include "Game/Actor/Action/actionAtOnWait.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class AtOnWaitNoHitRope : public AtOnWait {
    SEAD_RTTI_OVERRIDE(AtOnWaitNoHitRope, AtOnWait)
public:
    explicit AtOnWaitNoHitRope(const InitArg& arg);
    ~AtOnWaitNoHitRope() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x28
    const int* mAtkAttrType_s{};

    /// Four bytes that no function in the game reads or writes; the constructor only
    /// zero-initialises them. Their purpose is unknown, but they keep the class size at 0x38.
    // 0x30
    u32 _30{};
};
KSYS_CHECK_SIZE_NX150(AtOnWaitNoHitRope, 0x38);

}  // namespace uking::action
