#include "Game/Actor/NPC/AI/aiNPCTerrorAI.h"

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actSchedule.h"

namespace uking::ai {

NPCTerrorAI::NPCTerrorAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NPCTerrorAI::~NPCTerrorAI() = default;

// NON_MATCHING: the string comparison against "SitOnObject" and the construction of the empty
// string passed to goLimpFromHeadShotMaybe are scheduled in a different order and use a different
// register assignment; the values and the calls are identical.
void NPCTerrorAI::enter_(ksys::act::ai::InlineParamPack* params) {
    const int level = static_cast<int>(*mTerrorLevel_d);

    bool is_sitting;
    if (sead::SafeString(mActor->getASList()->getObjectName(59, true)) == "SitOnObject") {
        is_sitting = true;
    } else {
        mActor->getASList()->goLimpFromHeadShotMaybe(59, sead::SafeString(), 0);
        is_sitting = false;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    pack.addBool(*mIsReturnFromDemo_d, "IsReturnFromDemo", -1);
    pack.addBool(*mIsTimeOver_d, "IsTimeOver", -1);
    pack.addInt(level, "TerrorLevel", -1);
    pack.addBool(*mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon", -1);
    pack.addBool(is_sitting, "IsSitting", -1);
    pack.addVec3(*mTargetVel_d, "TargetVel", -1);
    pack.addActor(*mTerrorEmitter_d, "TerrorEmitter", -1);
    pack.addInt(*mTerrorLayer_d, "TerrorLayer", -1);

    mTerrorLevel = level;

    switch (level) {
    case 1:
        changeChild("身構える", &pack);
        break;
    case 2:
        changeChild("驚く", &pack);
        break;
    case 3:
        changeChild("敵遭遇", &pack);
        break;
    case 4:
        changeChild("逃走", &pack);
        break;
    case 5:
        changeChild("全力逃走", &pack);
        break;
    default:
        changeChild("身構える", &pack);
        setFailed();
        break;
    }
}

void NPCTerrorAI::calc_() {
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
    getCurrentChild()->setDynamicParam(*mIsTimeOver_d, "IsTimeOver");
    getCurrentChild()->setDynamicParam(static_cast<int>(*mTerrorLevel_d), "TerrorLevel");
    getCurrentChild()->setDynamicParam(*mTargetVel_d, "TargetVel");
    getCurrentChild()->setDynamicParam(*mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon");
    getCurrentChild()->setDynamicParam(*mTerrorEmitter_d, "TerrorEmitter");
    getCurrentChild()->setDynamicParam(*mTerrorLayer_d, "TerrorLayer");

    if (auto* schedule = mActor->getSchedule())
        schedule->mIsTerrorActive = true;

    if (isFinished() || isFailed()) {
        mFlags.set(Flag::Changeable);
        setFinished();
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        setFinished();
}

void NPCTerrorAI::leave_() {
    mActor->updateTalkAndLockOnAttention();

    if (auto* schedule = mActor->getSchedule())
        schedule->mIsTerrorActive = false;
}

// NON_MATCHING: the original materialises the result of the two child checks in a callee-saved
// register on the way to the shared tail block, while our build branches on the checks directly;
// the returned value is identical.
bool NPCTerrorAI::isChangeable() const {
    const bool is_in_escape = isCurrentChild("逃走") ? true : isCurrentChild("全力逃走");
    if (!is_in_escape)
        return false;
    return getCurrentChild()->isChangeable();
}

void NPCTerrorAI::loadParams_() {
    getStaticParam(&mTerrorEndTime_s, "TerrorEndTime");
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mIsReturnFromDemo_d, "IsReturnFromDemo");
    getDynamicParam(&mIsTimeOver_d, "IsTimeOver");
    getDynamicParam(&mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
    getDynamicParam(&mTerrorEmitter_d, "TerrorEmitter");
}

}  // namespace uking::ai
