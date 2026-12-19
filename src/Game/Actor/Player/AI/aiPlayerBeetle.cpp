#include "Game/Actor/Player/AI/aiPlayerBeetle.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"

namespace uking::ai {

PlayerBeetle::PlayerBeetle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool PlayerBeetle::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PlayerBeetle::enter_(ksys::act::ai::InlineParamPack* params) {
    if (hasPendingChildChange())
        changeChild(mPendingChildIdx);
    else
        changeChild("構え");
}

// NON_MATCHING: the compiler reloads mActor between the zero stores and emits separate 32-bit
// stores instead of merging mPlayerFlags4/mPlayerFlags5 and mStateFlags/mPlayerFlags3 into the
// original's two 64-bit stores; the logic, field order and values are identical.
void PlayerBeetle::calc_() {
    if (handlePendingChildChange())
        return;

    if (isCurrentChild("ビートル操作")) {
        uking::ui::isUiStateIdActive(10);
        setFinished();
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("構え"))
            return;

        static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 = 0;
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags5 = 0;
        static_cast<uking::act::Player*>(mActor)->mStateFlags = 0;
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 = 0;
        static_cast<uking::act::Player*>(mActor)->mBeetleState = 0;
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x100000;
        static_cast<uking::act::Player*>(mActor)->mWaterFallClimbSpeed.value = 0.0f;
        static_cast<uking::act::Player*>(mActor)->mWaterFallClimbSpeed.prev_value = 0.0f;
        changeChild("ビートル操作");

        if (static_cast<uking::act::Player*>(mActor)->mStateFlags & (1u << 27))
            return;
        if (static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 & (1u << 2))
            return;
        if (static_cast<uking::act::Player*>(mActor)->mPlayerFlags6.isOnBit(26))
            return;
        if (static_cast<uking::act::Player*>(mActor)->getASList()->invokeSequenceFunction(
                1, 1, &ksys::as::Sequence::isPlaying))
            static_cast<uking::act::Player*>(mActor)->stopUpperBodyAS(true);
    }
}

void PlayerBeetle::leave_() {
    auto& name = static_cast<uking::act::Player*>(mActor)->getEquipmentTypeName(0);
    static_cast<uking::act::Player*>(mActor)->mEquipmentTypeName.copy(name);
    static_cast<uking::act::Player*>(mActor)->stopUpperBodyAS(true);
}

bool PlayerBeetle::isChangeable() const {
    return false;
}

}  // namespace uking::ai
