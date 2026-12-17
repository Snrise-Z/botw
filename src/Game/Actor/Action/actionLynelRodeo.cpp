#include "Game/Actor/Action/actionLynelRodeo.h"

#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

LynelRodeo::LynelRodeo(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LynelRodeo::~LynelRodeo() = default;

bool LynelRodeo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LynelRodeo::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);

    auto* actor = mActor;
    auto* rideable = actor->getRideable();
    if (!rideable) {
        setFailed();
        return;
    }

    auto* controller = &rideable->mASController;
    controller->requestASForce();
    actor->getASList()->setObjectValue(1, 0, 0.0f);
    uking::act::playASByName(controller, uking::act::cASNameRideableRodeo);
}

void LynelRodeo::leave_() {
    ksys::act::ai::Action::leave_();
}

void LynelRodeo::loadParams_() {
    getStaticParam(&mForwardSpeed_s, "ForwardSpeed");
    getStaticParam(&mSideSpeed_s, "SideSpeed");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mTurnCheckAngleStep_s, "TurnCheckAngleStep");
}

// NON_MATCHING: our build keeps the masked ride state in a register, while the original spills it
// to a stack slot; this also makes the stack frame slightly smaller. Codegen only.
void LynelRodeo::calc_() {
    auto* actor = mActor;
    auto* rideable = actor->getRideable();
    if (!rideable)
        return setFailed();
    if ((rideable->mProcLink.mRideState & 0xff) == 0)
        return setFailed();

    auto* as_list = actor->getASList();
    if (!as_list)
        return setFailed();

    auto* cc = actor->getCharacterController();
    if (!cc)
        return;

    updateAnimalMotionFromAS(rideable, as_list, cc);
    if (rideable->mRideInputMoveType < 0)
        setFinished();
    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
