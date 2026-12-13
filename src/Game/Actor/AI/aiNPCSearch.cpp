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
    mIsNoticed = false;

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

// NON_MATCHING: the original reloads and re-checks the sight sensor pointer on every loop
// iteration and computes the source pool address differently; the values are identical, only
// codegen differs.
void NPCSearch::calc_() {
    if (isCurrentChild("音気づき")) {
        auto* awareness = mActor->getAwareness();
        if (awareness && awareness->mSightSensor) {
            for (int i = 0, n = awareness->mSightSensor->getSourcePool().getNumSources(); i < n;
                 ++i) {
                auto* source = awareness->mSightSensor->getSourcePool().getSource(i);
                if (source->getTargetLink() == uking::act::PlayerInfo::getSomeProcLink()) {
                    ksys::act::ai::InlineParamPack pack;
                    pack.addBool(false, "ForceNotice", -1);
                    pack.addActor(source->getTargetLink(), "TargetActor", -1);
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
