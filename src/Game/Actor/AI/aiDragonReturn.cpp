#include "Game/Actor/AI/aiDragonReturn.h"

#include "Game/Actor/actDragon.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

DragonReturn::DragonReturn(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DragonReturn::~DragonReturn() = default;

bool DragonReturn::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DragonReturn::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void DragonReturn::changeToMoveChild() {
    auto* dragon = sead::DynamicCast<act::Dragon>(mActor);
    if (!dragon || !dragon->getCharacterController())
        return;

    mSpeedBlend = 0.0f;
    const f32 displacement = dragon->getBoneMoveDeltaLength();
    mInitialSpeed = displacement * (1.0f / ksys::VFR::instance()->getDeltaFrame());
    sead::Vector3f front;
    dragon->calcFacingDir(&front);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(dragon->getMtx().getTranslation(), "TargetPos", -1);
    pack.addVec3(-front, "FrontDir", -1);
    changeChild("移動", &pack);
}

void DragonReturn::leave_() {
    mCloudEffect.fadeXLink();
}

void DragonReturn::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotateRate_s, "RotateRate");
    getStaticParam(&mChangeMoveHeight_s, "ChangeMoveHeight");
    getStaticParam(&mFinishHeight_s, "FinishHeight");
    getStaticParam(&mAngle_s, "Angle");
    getStaticParam(&mAvoidStartDistance_s, "AvoidStartDistance");
    getStaticParam(&mReturnStartFrame_s, "ReturnStartFrame");
}

}  // namespace uking::ai
