#include "Game/Actor/AI/aiRopeRoot.h"

#include "KingSystem/ActorSystem/Profiles/actRopeBase.h"

namespace uking::ai {

RopeRoot::RopeRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RopeRoot::~RopeRoot() = default;

bool RopeRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RopeRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mRopeActor = sead::DynamicCast<ksys::act::RopeBase>(getActor());
    mRopeLink.acquire(mRopeActor, false);
    changeChild("通常");
}

void RopeRoot::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed() || !mRopeLink.hasProc()) {
        changeChild("通常");
        return;
    }

    if (!child->isChangeable())
        return;

    if (isCurrentChild("通常")) {
        if (mRopeActor->isCut() && mRopeActor->getState() != 2)
            changeChild("切断");
        else if (mRopeActor->isBurntOut())
            changeChild("燃え尽き");
    } else if (isCurrentChild("切断")) {
        changeChild("通常");
    } else if (isCurrentChild("燃え尽き")) {
        if (mRopeActor->isBurntOut())
            changeChild("燃え尽き");
        else
            changeChild("通常");
    }
}

void RopeRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RopeRoot::loadParams_() {
    getMapUnitParam(&mRopeFlag_m, "RopeFlag");
    getMapUnitParam(&mRopeAlwaysUpdateRigidParam_m, "RopeAlwaysUpdateRigidParam");
}

}  // namespace uking::ai
