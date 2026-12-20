#include "Game/Actor/Action/actionDemoKokkoAngry.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Sound/sndBgmGroup.h"
#include "KingSystem/Sound/sndSound.h"

namespace uking::action {

DemoKokkoAngry::DemoKokkoAngry(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoKokkoAngry::~DemoKokkoAngry() = default;

bool DemoKokkoAngry::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: codegen only. The same calls, constants, branches and field updates are used, but
// this build combines the adjacent stores that write the timer rate and the unused trailing field
// into a single wider store, whereas the original keeps them separate.
void DemoKokkoAngry::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS("Angry", false, 0, 0, -1.0f);

    // Hold the Kokko in place while the demo plays.
    if (auto* controller = getActor()->getCharacterController()) {
        controller->setSpeed(0.0f);
        controller->setAngularVelocity(sead::Vector3f::zero);
    } else if (auto* body = getActor()->getMainBody()) {
        body->setLinearVelocity(sead::Vector3f::zero);
    }

    // The Kokko is an enemy: set bit 6 of its interest target flags.
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor()))
        enemy->mInterestTargetFlags.setBit(6);

    // Tell the rest of the game that the Kokko event is running.
    ksys::gdt::setBoolByKey(true, "Kokko_Event_Running", false);

    mTimer.reset(*mWaitTime_s, -1.0f);
    _34 = 0.0f;

    // Bring the Kokko background music back in.
    if (auto* bgm_group = ksys::snd::getBgmGroup())
        bgm_group->setBgmEnabled(true);
}

void DemoKokkoAngry::leave_() {
    ksys::act::ai::Action::leave_();
}

void DemoKokkoAngry::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
}

void DemoKokkoAngry::calc_() {
    mTimer.update();
    // Finish as soon as the wait time is over and the angry animation has ended.
    if (mTimer.value <= sead::Mathf::epsilon()) {
        if (isFinishedAS(0, 0))
            setFinished();
    }
}

}  // namespace uking::action
