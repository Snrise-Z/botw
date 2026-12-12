#include "Game/Actor/AI/aiStalEnemyGrabShootOwnPart.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

StalEnemyGrabShootOwnPart::StalEnemyGrabShootOwnPart(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

StalEnemyGrabShootOwnPart::~StalEnemyGrabShootOwnPart() = default;

bool StalEnemyGrabShootOwnPart::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void StalEnemyGrabShootOwnPart::enter_(ksys::act::ai::InlineParamPack* params) {
    switch (uking::act::pickRandomStalGrabPart(mActor)) {
    case 1: {
        ksys::act::ai::InlineParamPack pack;
        pack.addInt(1, "PartIndex", -1);
        changeChild("左腕掴み", &pack);  // "Left arm grab"
        break;
    }
    case 2: {
        ksys::act::ai::InlineParamPack pack;
        pack.addInt(2, "PartIndex", -1);
        changeChild("アゴ掴み", &pack);  // "Jaw grab"
        break;
    }
    case 3: {
        ksys::act::ai::InlineParamPack pack;
        pack.addInt(3, "PartIndex", -1);
        changeChild("肋骨掴み", &pack);  // "Rib grab"
        break;
    }
    case 4: {
        ksys::act::ai::InlineParamPack pack;
        pack.addInt(4, "PartIndex", -1);
        changeChild("肋骨掴み", &pack);  // "Rib grab"
        break;
    }
    case 5: {
        ksys::act::ai::InlineParamPack pack;
        pack.addInt(5, "PartIndex", -1);
        changeChild("肋骨掴み", &pack);  // "Rib grab"
        break;
    }
    case 6: {
        ksys::act::ai::InlineParamPack pack;
        pack.addInt(6, "PartIndex", -1);
        changeChild("肋骨掴み", &pack);  // "Rib grab"
        break;
    }
    default:
        setFailed();
        break;
    }
}

void StalEnemyGrabShootOwnPart::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("投げる")) {  // "Throw"
            setFinished();
            return;
        }

        if (child->isFinished() && mActor->getConnectedCalcChild()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("投げる", &pack);  // "Throw"
        } else {
            setFailed();
        }
        return;
    }

    if (isCurrentChild("投げる")) {  // "Throw"
        child->getDynamicParamImpl<sead::Vector3f>(
            mTargetPos_d, "TargetPos",
            &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f,
                                                         ksys::AIDefParamType::Vec3>);
    }
}

void StalEnemyGrabShootOwnPart::leave_() {
    mActor->resetConnectedCalcChild(false);
}

void StalEnemyGrabShootOwnPart::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
