#include "Game/Actor/Action/actionDestPointMoveBase.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

DestPointMoveBase::DestPointMoveBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DestPointMoveBase::~DestPointMoveBase() = default;

bool DestPointMoveBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DestPointMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mASName_d.isEmpty())
        return;

    playAS(mASName_d.cstr(), *mIsIgnoreSame_d, *mASSlot_d, *mSequenceBank_d, -1.0f);
}

void DestPointMoveBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void DestPointMoveBase::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getDynamicParam(&mASSlot_d, "ASSlot");
    getDynamicParam(&mSequenceBank_d, "SequenceBank");
    getDynamicParam(&mIsIgnoreSame_d, "IsIgnoreSame");
    getDynamicParam(&mASName_d, "ASName");
}

void DestPointMoveBase::calc_() {
    updateMoveDir();

    auto* actor = getActor();
    auto* as_list = actor->getASList();
    auto* cc = actor->getCharacterController();
    if (!as_list || !cc) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    sead::Vector3f dir = mMoveDir;
    dir.normalize();
    cc->setRequestedVelocity(dir);
    cc->updateVelocity(dir);
    cc->setSpeed(*mSpeed_s * 30.0f);
    cc->update();

    // The actor has arrived once its horizontal distance to the destination is very small.
    const f32 dist = sead::Mathf::sqrt(mMoveDir.x * mMoveDir.x + mMoveDir.z * mMoveDir.z);
    if (dist <= 0.1f && dist >= -0.1f) {
        setFinished();
        mFlags.set(Flag::Changeable);
    }
}

void DestPointMoveBase::updateMoveDir() {}

}  // namespace uking::action
