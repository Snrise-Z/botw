#include "Game/Actor/AI/aiNPCSurprised.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

NPCSurprised::NPCSurprised(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NPCSurprised::~NPCSurprised() = default;

bool NPCSurprised::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NPCSurprised::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void NPCSurprised::calc_() {
    if (isCurrentChild("驚く")) {
        if (!getCurrentChild()->isFinished())
            return;
        if (*mIsNeedUnEquipWeapon_d && !isWeaponHolsteredMaybe(mActor, 0))
            changeChild("納刀", nullptr);
        else
            setFinished();
    } else if (isCurrentChild("納刀") && getCurrentChild()->isFinished()) {
        setFinished();
    }
}

void NPCSurprised::leave_() {
    setNpcThreatReactionEnabledMaybe(mActor, true);
    mActor->updateTalkAndLockOnAttention();
}

void NPCSurprised::loadParams_() {
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon");
    getDynamicParam(&mTerrorEmitter_d, "TerrorEmitter");
}

}  // namespace uking::ai
