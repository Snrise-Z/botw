#pragma once

#include <container/seadRingBuffer.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class EnemySearchHorse : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemySearchHorse, ksys::act::ai::Ai)
public:
    explicit EnemySearchHorse(const InitArg& arg);
    ~EnemySearchHorse() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isHorseRideableAndReachable(ksys::act::BaseProcLink* link);

protected:
    void calc_() override;

private:
    void changeToAnger();
    inline void changeToHorseNotFound(ksys::act::ai::InlineParamPack* params = nullptr);
    void changeToGoStraightOrHorseNotFound();
    bool tryKeepGoingStraight();

    const int* mRepathTime_s{};
    const float* mSearchDist_s{};
    const float* mRideRadius_s{};
    const bool* mNoWeaponRiding_s{};
    ksys::act::BaseProcLink mHorse;
    sead::FixedRingBuffer<ksys::act::BaseProcLink, 8> mHorseLinks;
    ksys::Timer mRepathTimer;
    ksys::act::BaseProcLink mAngerTarget;
};
KSYS_CHECK_SIZE_NX150(EnemySearchHorse, 0x120);

/// Selects a horse from the rider's sight sensor (0x71003ba1c4).
bool findReachableRideableHorse(EnemySearchHorse* search, ksys::act::BaseProcLink* link);

}  // namespace uking::ai
