#include "Game/Actor/AI/aiPriestBossCloneBananaMode.h"

#include "Game/Actor/System/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

PriestBossCloneBananaMode::PriestBossCloneBananaMode(const InitArg& arg)
    : PriestBossBananaMode(arg) {}

PriestBossCloneBananaMode::~PriestBossCloneBananaMode() = default;

bool PriestBossCloneBananaMode::init_(sead::Heap* heap) {
    return PriestBossBananaMode::init_(heap);
}

void PriestBossCloneBananaMode::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f target_pos = sead::Vector3f::zero;
    if (getPriestBossMetaAIUnit()->mTargetActorLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&getPriestBossMetaAIUnit()->mTargetActorLink, &accessor);
        accessor.getActorMtx().getTranslation(target_pos);
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addActor(getPriestBossMetaAIUnit()->mTargetActorLink, "TargetActor", -1);
    changeChild("バナナ夢中", &pack);
    mFlags.set(Flag::Changeable);
}

// NON_MATCHING: codegen only. The compiler keeps the bit-index temporaries of the two flag tests
// in separate stack slots instead of reusing the child name temporary's slot, as the base class
// does; the control flow and all values are identical.
void PriestBossCloneBananaMode::calc_() {
    using MetaFlag = uking::act::PriestBossMetaAIUnit::Flag;

    if (!isCurrentChild("バナナ夢中")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            setFinished();
        return;
    }

    if (isChangeable() &&
        !getPriestBossMetaAIUnit()->mFlags.isOnBit(MetaFlag(MetaFlag::IsBananaMode))) {
        changeChild("解除", nullptr);
        return;
    }

    if (!getPriestBossMetaAIUnit()->mFlags.isOnBit(MetaFlag(MetaFlag::HasBaitItem)))
        return;

    sead::Vector3f target_pos = sead::Vector3f::zero;
    if (getPriestBossMetaAIUnit()->mTargetActorLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&getPriestBossMetaAIUnit()->mTargetActorLink, &accessor);
        accessor.getActorMtx().getTranslation(target_pos);
    }

    getCurrentChild()->setDynamicParam(target_pos, "TargetPos");
    getCurrentChild()->setDynamicParam(getPriestBossMetaAIUnit()->mTargetActorLink, "TargetActor");
}

void PriestBossCloneBananaMode::leave_() {
    PriestBossBananaMode::leave_();
}

void PriestBossCloneBananaMode::loadParams_() {
    PriestBossBananaMode::loadParams_();
}

}  // namespace uking::ai
