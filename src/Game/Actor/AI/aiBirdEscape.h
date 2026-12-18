#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class BirdEscape : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BirdEscape, ksys::act::ai::Ai)
public:
    explicit BirdEscape(const InitArg& arg);
    ~BirdEscape() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// The escape AI never lets its parent change to another child on its own.
    bool isChangeable() const override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mForceEndTimer_s{};
    // static_param at offset 0x40
    const bool* mIsUseEscapeBefore_s{};
    // static_param at offset 0x48
    const bool* mIsUseEscapeEnd_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // map_unit_param at offset 0x58
    const bool* mIsLocatorCreate_m{};

    /// Restores the character controller's motion type when the escape ends.
    /* 0x60 */ ksys::act::CCAccessor mCCAccessor;
    /// Counts down while the actor escapes; the escape is force-ended once it runs out.
    /* 0x68 */ ksys::Timer mTimer{};
    /// Set when the pre-escape child ("逃走前") must be skipped: the actor was created by a
    /// locator, or its root AI is the variant with index 4.
    /* 0x74 */ bool mSkipEscapeBefore{};
};
KSYS_CHECK_SIZE_NX150(BirdEscape, 0x78);

}  // namespace uking::ai
