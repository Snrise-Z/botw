#include "Game/Actor/Action/actionSiteBossSwordShieldRepair.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSiteBoss.h"

namespace uking::action {

SiteBossSwordShieldRepair::SiteBossSwordShieldRepair(const InitArg& arg) : OnetimeStopASPlay(arg) {}

SiteBossSwordShieldRepair::~SiteBossSwordShieldRepair() = default;

bool SiteBossSwordShieldRepair::init_(sead::Heap*) {
    mSkippedRepairCount = 0;
    return true;
}

// NON_MATCHING: The first-repair flag is combined with the second HP test rather than with
// bit 19. The same three conditions must hold before checking the skip count.
void SiteBossSwordShieldRepair::enter_(ksys::act::ai::InlineParamPack* params) {
    mSkipRepair = false;
    if (auto* boss = sead::DynamicCast<act::SiteBoss>(mActor)) {
        bool first_low_hp_repair = false;
        if (act::checkHpRate(boss, 0.5f) && boss->mFlags.isOff(0x180000)) {
            first_low_hp_repair = true;
            boss->mFlags.setBit(20);
        }

        bool repair = false;
        if (boss->mStateFlags.isOnAll(6)) {
            if (act::checkHpRate(boss, 0.5f) && !first_low_hp_repair && boss->mFlags.isOffBit(19) &&
                mSkippedRepairCount <= 1) {
                ++mSkippedRepairCount;
            } else {
                mSkippedRepairCount = 0;
                boss->mStateFlags.resetBit(2);
                act::SiteBoss::sendMessageToLinkedActors(boss, mActor);
                repair = true;
            }
        }
        if (!repair) {
            mSkipRepair = true;
            playAS("Wait", false, 0, 0, -1.0f);
            setFinished();
            return;
        }
    }

    OnetimeStopASPlay::enter_(params);
    playAS("Shield_Repair", false, 3, 0, -1.0f);
}

void SiteBossSwordShieldRepair::leave_() {
    OnetimeStopASPlay::leave_();
}

void SiteBossSwordShieldRepair::loadParams_() {
    OnetimeStopASPlay::loadParams_();
}

void SiteBossSwordShieldRepair::calc_() {
    if (mSkipRepair)
        setFinished();
    else
        OnetimeStopASPlay::calc_();
}

}  // namespace uking::action
