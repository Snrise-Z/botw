#include "Game/Actor/AI/aiSleepSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

SleepSelect::SleepSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SleepSelect::~SleepSelect() = default;

bool SleepSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SleepSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    // Enemies that a "put to sleep" action is holding in its attack state are sleeping.
    if (checkASHoldEventActive(getActor(), 0x13, nullptr, false, false)) {
        changeChild("睡眠中", params);
        return;
    }

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor())) {
        // Whether the enemy is asleep.
        if (enemy->mInterestTargetFlags.isOnBit(8)) {
            changeChild("睡眠中", params);
            return;
        }
    }

    changeChild("活動中", params);
}

void SleepSelect::calc_() {}

void SleepSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool SleepSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool SleepSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

void SleepSelect::loadParams_() {}

}  // namespace uking::ai
