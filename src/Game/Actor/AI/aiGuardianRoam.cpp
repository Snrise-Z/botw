#include "Game/Actor/AI/aiGuardianRoam.h"

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

GuardianRoam::GuardianRoam(const InitArg& arg) : GuardianAI(arg) {}

GuardianRoam::~GuardianRoam() = default;

bool GuardianRoam::init_(sead::Heap* heap) {
    return GuardianAI::init_(heap);
}

void GuardianRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    GuardianAI::enter_(params);

    auto* guardian = getGuardian();
    if (!guardian) {
        setFailed();
        return;
    }

    sead::Vector3f home_pos;
    guardian->getHomePos(&home_pos);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(home_pos, "DynTargetPos", -1);
    pack.addVec3(mActor->getMtx().getTranslation(), "DynStartPos", -1);
    changeChild("移動", &pack);
    mMoveAngle = 0.0f;
    mMoveTimer = 0.0f;
}

void GuardianRoam::leave_() {
    GuardianAI::leave_();
}

void GuardianRoam::loadParams_() {
    GuardianAI::loadParams_();
    getStaticParam(&mMoveTime_s, "MoveTime");
    getStaticParam(&mMoveRadius_s, "MoveRadius");
}

}  // namespace uking::ai
