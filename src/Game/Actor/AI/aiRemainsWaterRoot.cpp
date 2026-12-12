#include "Game/Actor/AI/aiRemainsWaterRoot.h"

#include "Game/Actor/AI/aiRemainsWaterBattleInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

RemainsWaterRoot::RemainsWaterRoot(const InitArg& arg) : RemainsRoot(arg) {}

RemainsWaterRoot::~RemainsWaterRoot() = default;

bool RemainsWaterRoot::init_(sead::Heap* heap) {
    return RemainsRoot::init_(heap);
}

void RemainsWaterRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    RemainsRoot::enter_(params);
}

void RemainsWaterRoot::calc_() {
    RemainsRoot::calc_();
    updateChildAction(false);
}

void RemainsWaterRoot::leave_() {
    RemainsRoot::leave_();
    unregisterBattleInfo();
}

void RemainsWaterRoot::loadParams_() {
    RemainsRoot::loadParams_();
    getAITreeVariable(&mRemainsWaterBattleInfo_a, "RemainsWaterBattleInfo");
}

void RemainsWaterRoot::updateChildAction(bool onEnter) {
    if (onEnter) {
        changeChildByWaterRelicPhase(true);
        return;
    }

    auto* child = getCurrentChild();
    if (!child)
        return;

    if (child->isFinished() || child->isFailed() || child->isChangeable())
        changeChildByWaterRelicPhase(false);
}

s32 RemainsWaterRoot::getWaterRelicPhase(bool onEnter) {
    if (onEnter) {
        if (!ksys::gdt::getFlag_IsPlayed_Demo112_0())
            return 0;
        if (ksys::gdt::getFlag_Water_Relic_Step4())
            return 3;
    } else {
        if (isCurrentChild("水中待機"))
            return ksys::gdt::getFlag_IsPlayed_Demo112_0();
        if (!isCurrentChild("水上待機"))
            return isCurrentChild("遺物戦中") ? 2 : 3;
    }

    return ksys::gdt::getFlag_Water_Relic_BattleTime() ? 2 : 1;
}

void RemainsWaterRoot::registerBattleInfo() {
    *static_cast<RemainsWaterBattleInfo**>(mRemainsWaterBattleInfo_a) = &mBattleInfo;
    mBattleInfo.reset();

    if (ksys::gdt::getFlag_Water_Relic_BreakWeakPoint1())
        ++mBattleInfo.mBrokenWeakPointCount;
    if (ksys::gdt::getFlag_Water_Relic_BreakWeakPoint2())
        ++mBattleInfo.mBrokenWeakPointCount;
    if (ksys::gdt::getFlag_Water_Relic_BreakWeakPoint3())
        ++mBattleInfo.mBrokenWeakPointCount;
    if (ksys::gdt::getFlag_Water_Relic_BreakWeakPoint4())
        ++mBattleInfo.mBrokenWeakPointCount;
}

void RemainsWaterRoot::unregisterBattleInfo() {
    RemainsWaterBattleInfo** slot =
        static_cast<RemainsWaterBattleInfo**>(mRemainsWaterBattleInfo_a);
    if (slot && *slot == &mBattleInfo)
        *slot = nullptr;
}

void RemainsWaterRoot::changeChildByWaterRelicPhase(bool onEnter) {
    switch (getWaterRelicPhase(onEnter)) {
    case 0:
        if (isCurrentChild("水中待機"))
            return;
        changeChild("水中待機");
        unregisterBattleInfo();
        return;

    case 1:
        if (isCurrentChild("水上待機"))
            return;
        unregisterBattleInfo();
        changeChild("水上待機");
        return;

    case 2:
        if (isCurrentChild("遺物戦中")) {
            if (mRemainsWaterBattleInfo_a &&
                *static_cast<RemainsWaterBattleInfo**>(mRemainsWaterBattleInfo_a) == nullptr)
                registerBattleInfo();
        } else {
            if (mRemainsWaterBattleInfo_a)
                registerBattleInfo();
            changeChild("遺物戦中");
        }
        return;

    default:
        if (isCurrentChild("通常行動"))
            return;
        changeToNormalAction();
        unregisterBattleInfo();
        return;
    }
}

void RemainsWaterRoot::changeToNormalAction() {
    mActor->xlinkEventOn(0x19, true, false);
    changeChild("通常行動");
}

}  // namespace uking::ai
