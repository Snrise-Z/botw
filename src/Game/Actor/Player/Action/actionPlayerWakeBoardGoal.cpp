#include "Game/Actor/Player/Action/actionPlayerWakeBoardGoal.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actPlayerRagdollPhysics.h"
#include "Game/Actor/Player/actWakeBoardPhysics.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerWakeBoardGoal::PlayerWakeBoardGoal(const InitArg& arg) : PlayerAction(arg) {}

PlayerWakeBoardGoal::~PlayerWakeBoardGoal() = default;

void PlayerWakeBoardGoal::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x800000;
    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x20000;
    mActor->getASList()->playAS(mASName_d.cstr(), -1.0f);
}

void PlayerWakeBoardGoal::leave_() {
    if (auto* as_list = mActor->getASList()) {
        if (as_list->isUsingBasePartialAnmBoneTargets())
            as_list->applyPartialAnmBoneTargets();
    }
}

void PlayerWakeBoardGoal::loadParams_() {
    getDynamicParam(&mASName_d, "ASName");
}

// NON_MATCHING: only register allocation and instruction scheduling differ. The original loads
// the player pointer before evaluating mASName_d.cstr(), this build loads it afterwards.
void PlayerWakeBoardGoal::calc_() {
    const char* as_name = mASName_d.cstr();
    if (mActor->getASList()->getCurrentASName(0, 0) != as_name)
        mActor->getASList()->playAS(mASName_d.cstr(), -1.0f);

    auto* player = static_cast<uking::act::Player*>(mActor);
    player->mWaterFallClimbSpeed.value = 0.0f;
    player->mWaterFallClimbSpeed.prev_value = 0.0f;

    if (auto* physics =
            static_cast<uking::act::Player*>(mActor)->getRagdollPhysics()->mWakeBoardPhysics) {
        if (physics->mConnectRopeBody) {
            physics->calc(mActor->getASList(),
                          (static_cast<uking::act::Player*>(mActor)->mStateFlags >> 17) & 1);

            if (auto* cc = mActor->getCharacterController()) {
                sead::Vector3f velocity;
                cc->getVelocity(&velocity);
                static_cast<uking::act::Player*>(mActor)->mFacingYawIdx =
                    sead::MathCalcCommon<f32>::atan2Idx(velocity.x, velocity.z);
            }
        }
    }

    setFinished();
}

bool PlayerWakeBoardGoal::isChangeable() const {
    return false;
}

}  // namespace uking::action
