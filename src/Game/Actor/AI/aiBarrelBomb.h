#pragma once

#include "Game/Actor/AI/aiSimpleLiftable.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class BarrelBomb : public SimpleLiftable {
    SEAD_RTTI_OVERRIDE(BarrelBomb, SimpleLiftable)
public:
    explicit BarrelBomb(const InitArg& arg);

    // NON_MATCHING: the original inlines MessageReceiverLifted's destructor here (through
    // SimpleLiftable's inline destructor); that destructor is defined out of line, so this one
    // calls it instead. Codegen only.
    ~BarrelBomb() override = default;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // map_unit_param at offset 0xc8
    const bool* mIsFixedPlace_m{};
    /// Whether enter_() has already switched the actor's main body to a fixed motion type.
    /* 0xd0 */ bool mIsMotionTypeFixed{};
};
KSYS_CHECK_SIZE_NX150(BarrelBomb, 0xd8);

}  // namespace uking::ai
