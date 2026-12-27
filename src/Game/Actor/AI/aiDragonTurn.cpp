#include "Game/Actor/AI/aiDragonTurn.h"

#include "Game/Actor/actDragon.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

DragonTurn::DragonTurn(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DragonTurn::~DragonTurn() = default;

bool DragonTurn::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DragonTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!sead::DynamicCast<act::Dragon>(mActor))
        return;

    changeToMoveChild();
    mAvoidDistance = *mAvoidStartDistance_s;
    mFlags.set(Flag::Changeable);
}

void DragonTurn::changeToMoveChild() {
    auto* dragon = sead::DynamicCast<act::Dragon>(mActor);
    if (!dragon || !dragon->getCharacterController())
        return;

    mTargetBlend = 1.0f;
    mSpeedBlend = 0.0f;
    const f32 displacement = dragon->getBoneMoveDeltaLength();
    mInitialSpeed = displacement * (1.0f / ksys::VFR::instance()->getDeltaFrame());
    mTurnTarget.set(0.0f, 0.0f, 0.0f);

    sead::Vector3f front;
    dragon->calcFacingDir(&front);
    sead::Vector3f target;
    calcMoveTarget(&target, front);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    pack.addVec3(-front, "FrontDir", -1);
    changeChild("移動", &pack);
}

void DragonTurn::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DragonTurn::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAvoidStartDistance_s, "AvoidStartDistance");
    getDynamicParam(&mTargetVec_d, "TargetVec");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
