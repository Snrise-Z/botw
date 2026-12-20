#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class ReflectableEscape : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ReflectableEscape, ksys::act::ai::Ai)
public:
    explicit ReflectableEscape(const InitArg& arg);
    ~ReflectableEscape() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Whether the actor faces the target and the escape position lies in the direction of the
    /// target.
    bool isFacingTargetAndEscapePosTowardTarget();

    /// Computes an escape position that is @a dist away from the actor, either along the
    /// direction away from @a target_pos or, when the actor is on top of it, behind the actor.
    void calcEscapePos(sead::Vector3f* out, const sead::Vector3f* target_pos, f32 dist);

    // static_param at offset 0x38
    const float* mEscapeDist_s{};
    // static_param at offset 0x40
    const float* mNearDist_s{};
    // static_param at offset 0x48
    const float* mEscapeTimer_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // 0x58
    sead::Vector3f mEscapePos{0.0f, 0.0f, 0.0f};
    // 0x64
    ksys::Timer mEscapeTimer{};
};
KSYS_CHECK_SIZE_NX150(ReflectableEscape, 0x70);

}  // namespace uking::ai
