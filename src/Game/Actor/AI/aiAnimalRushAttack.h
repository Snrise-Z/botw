#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class AnimalRushAttack : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AnimalRushAttack, ksys::act::ai::Ai)
public:
    explicit AnimalRushAttack(const InitArg& arg);
    ~AnimalRushAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    /// Checks whether the path towards the target is clear and stores the position to rush to in
    /// @ref mRushPos. When @a force is true the hit position is stored even if the path is blocked.
    bool isRushPathClear(bool force);

    // static_param at offset 0x38
    const int* mUpdateTargetPosTime_s{};
    // static_param at offset 0x40
    const float* mAttackPosOffsetLength_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};
    // 0x50
    ksys::Timer mUpdateTargetPosTimer;
    // 0x5c
    sead::Vector3f mRushPos;
    // 0x68 (unused: the constructor zero-initialises it, but nothing reads it)
    bool _68{};
};
KSYS_CHECK_SIZE_NX150(AnimalRushAttack, 0x70);

}  // namespace uking::ai
