#include "Game/Actor/AI/aiBattleBgmRequestFinishTag.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndBattleBgmGroup.h"

namespace uking::ai {

BattleBgmRequestFinishTag::BattleBgmRequestFinishTag(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BattleBgmRequestFinishTag::~BattleBgmRequestFinishTag() = default;

bool BattleBgmRequestFinishTag::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void BattleBgmRequestFinishTag::enter_(ksys::act::ai::InlineParamPack* params) {
    mLastBasicSig = mActor->checkBasicSig();
    changeChild("待機");
}

void BattleBgmRequestFinishTag::calc_() {
    const bool is_sig_on = mActor->checkBasicSig();

    if (!mLastBasicSig && is_sig_on) {
        if (auto* group = ksys::snd::getBattleBgmGroup())
            group->requestFinish();
    }

    mLastBasicSig = is_sig_on;
}

void BattleBgmRequestFinishTag::leave_() {
    ksys::act::ai::Ai::leave_();
}

void BattleBgmRequestFinishTag::loadParams_() {}

}  // namespace uking::ai
