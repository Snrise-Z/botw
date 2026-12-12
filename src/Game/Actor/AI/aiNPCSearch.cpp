#include "Game/Actor/AI/aiNPCSearch.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

NPCSearch::NPCSearch(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NPCSearch::~NPCSearch() = default;

bool NPCSearch::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NPCSearch::enter_(ksys::act::ai::InlineParamPack* params) {
    _50 = false;

    if (*mIsHearing_d) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        pack.addActor(*mTarget_d, "TargetActor", -1);
        changeChild("音気づき", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(false, "ForceNotice", -1);
        pack.addActor(*mTarget_d, "TargetActor", -1);
        changeChild("プレイヤー発見", &pack);
    }
}

// NON_MATCHING: sead::PtrArrayImpl::at is inlined at the call site while the original calls it
// out-of-line, which also changes the surrounding register allocation; only codegen differs.
void NPCSearch::calc_() {
    if (isCurrentChild("音気づき")) {
        auto* awareness = mActor->getAwareness();
        if (awareness && awareness->mSightSensor) {
            for (int i = 0, n = awareness->mSightSensor->mInfos.size(); i < n; ++i) {
                auto* info = awareness->mSightSensor->mInfos[i];
                if (info->mLink == uking::act::PlayerInfo::getSomeProcLink()) {
                    ksys::act::ai::InlineParamPack pack;
                    pack.addBool(false, "ForceNotice", -1);
                    pack.addActor(info->mLink, "TargetActor", -1);
                    changeChild("プレイヤー発見", &pack);
                }
            }
        }
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        setFinished();
}

void NPCSearch::leave_() {
    ksys::act::ai::Ai::leave_();
}

void NPCSearch::loadParams_() {
    getDynamicParam(&mIsHearing_d, "IsHearing");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTarget_d, "Target");
}

}  // namespace uking::ai
