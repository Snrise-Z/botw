#include "Game/Actor/Action/actionMoveByAnimeDriven.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

MoveByAnimeDriven::MoveByAnimeDriven(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MoveByAnimeDriven::~MoveByAnimeDriven() = default;

bool MoveByAnimeDriven::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

inline bool MoveByAnimeDriven::attachTargetBone_(ksys::as::ASList* as_list) {
    sead::SafeString current_bone_name("");
    if (const auto& key = as_list->mAnimDrivenBone; key.isValid()) {
        const auto* unit =
            mActor->getModel()->getUnits().unsafeAt(key.model_unit_index)->mModelUnit;
        current_bone_name = unit->getBoneName(key.bone_index);
    }
    if (current_bone_name == mTargetBoneName_s)
        return false;

    as_list->setBone(mTargetBoneName_s);
    mIsBoneAttached = true;
    return true;
}

void MoveByAnimeDriven::enter_(ksys::act::ai::InlineParamPack*) {
    mIsBoneAttached = false;
    auto* as_list = mActor->getASList();
    if (!as_list) {
        setFailed();
        return;
    }

    playAS(getASName(), *mIsIgnoreSameAS_s, 0, 0, -1.0f);
    if (!as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::isPlaying)) {
        setFailed();
        return;
    }

    if (!mTargetBoneName_s.isEmpty() && attachTargetBone_(as_list)) {
        if (!as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::isPlaying) ||
            !as_list->mAnimDrivenBone.isValid()) {
            setFailed();
            return;
        }
    }

    if (*mIsChangeable_s)
        mFlags.set(Flag::Changeable);
}

void MoveByAnimeDriven::leave_() {
    if (!mIsBoneAttached)
        return;

    mIsBoneAttached = false;
    mActor->getASList()->resetBone();
}

void MoveByAnimeDriven::loadParams_() {
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getStaticParam(&mTargetBoneName_s, "TargetBoneName");
}

// NON_MATCHING: the controller state is compared directly instead of being saved to a local
// and loaded back before the hover check.
void MoveByAnimeDriven::calc_() {
    auto* as_list = mActor->getASList();
    auto* cc = mActor->getCharacterController();
    if (!as_list || !cc) {
        setFailed();
        return;
    }

    if (cc->getState() == s32(ksys::act::MotionType::Hover)) {
        auto move = as_list->getAnimDrivenMoveVec();
        auto rot = as_list->getAnimDrivenRotVec();
        move.rotate(mActor->getMtx());
        const f32 speed = move.normalize();
        if (move == sead::Vector3f(0.0f, 0.0f, 0.0f))
            move = cc->mVelocity;

        cc->setSpeedScale(1.0f);
        cc->setVelocityScale(0.0f);
        cc->setRequestedVelocity(move);
        cc->setSpeed(speed * 30.0f);
        rot *= 30.0f;
        cc->setAngularVelocity(rot);
    } else {
        applyAnimDrivenMotion();
    }

    if (as_list->getCurrentASName(0, 0) == getASName() && isFinishedAS(0, 0))
        setFinished();
}

const char* MoveByAnimeDriven::getASName() {
    return mASKeyName_s.cstr();
}

void MoveByAnimeDriven::applyAnimDrivenMotion() {
    auto* as_list = mActor->getASList();
    auto* cc = mActor->getCharacterController();
    if (as_list && cc)
        act::applyAnimDrivenMotionToCharacterControllerScaled(as_list, cc, 1.0f);
}

}  // namespace uking::action
