#include "Game/Actor/AI/aiSunazarashiEscapeMove.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

SunazarashiEscapeMove::SunazarashiEscapeMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SunazarashiEscapeMove::~SunazarashiEscapeMove() = default;

bool SunazarashiEscapeMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SunazarashiEscapeMove::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f dir = getActor()->getMtx().getBase(2);
    dir.normalize();

    auto* cc = getActor()->getCharacterController();
    auto* as_list = getActor()->getASList();
    if (cc) {
        cc->setVelocityScale(0.0f);
        cc->setSpeedScale(1.0f);
        cc->setRequestedVelocity(dir);
        as_list->setObjectValue(10, 0, cc->getSpeed() / 30.0f);
    }

    if (as_list->isObjectState(0x42, 10))
        changeChild("逃走", params);
    else
        changeChild("地上逃走", params);
}

// NON_MATCHING: the compiler allocates the SafeString base vtable and the key literal to
// different registers; the calls, conditions and control flow are identical.
void SunazarashiEscapeMove::calc_() {
    auto* cc = getActor()->getCharacterController();
    auto* as_list = getActor()->getASList();
    if (cc)
        as_list->setObjectValue(10, 0, cc->getSpeed() / 30.0f);

    const bool is_ground_escape = as_list->isObjectState(0x42, 10);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);

    if (is_ground_escape) {
        if (isCurrentChild("地上逃走"))
            changeChild("逃走", &pack);
        else
            getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
    } else {
        if (isCurrentChild("逃走"))
            changeChild("地上逃走", &pack);
        else
            getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
    }
}

void SunazarashiEscapeMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SunazarashiEscapeMove::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
