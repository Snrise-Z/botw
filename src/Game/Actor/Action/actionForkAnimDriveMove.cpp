#include "Game/Actor/Action/actionForkAnimDriveMove.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelUnit.h"

namespace uking::action {

ForkAnimDriveMove::ForkAnimDriveMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkAnimDriveMove::~ForkAnimDriveMove() = default;

bool ForkAnimDriveMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkAnimDriveMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsBoneAttached = false;

    auto* as_list = mActor->getASList();
    if (!as_list) {
        setFailed();
        return;
    }

    if (!mTargetBone_s.isEmpty()) {
        sead::SafeString current_bone_name("");
        if (as_list->mBoneIndex != -1 && as_list->mBoneIndex2 != -1) {
            current_bone_name =
                mActor->getModel()->getUnits()[as_list->mBoneIndex]->mModelUnit->getBoneName(
                    as_list->mBoneIndex2);
        }

        if (current_bone_name != mTargetBone_s) {
            as_list->setBone(mTargetBone_s);
            mIsBoneAttached = true;
            if (!as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::isPlaying) ||
                as_list->mBoneIndex == -1 || as_list->mBoneIndex2 == -1) {
                setFailed();
                return;
            }
        }
    }

    mFlags.set(Flag::Changeable);
}

void ForkAnimDriveMove::leave_() {
    if (!mIsBoneAttached)
        return;

    mIsBoneAttached = false;
    mActor->getASList()->resetBone();
}

void ForkAnimDriveMove::loadParams_() {
    getStaticParam(&mTargetBone_s, "TargetBone");
}

void ForkAnimDriveMove::calc_() {
    auto* as_list = mActor->getASList();
    auto* cc = mActor->getCharacterController();
    if (!as_list || !cc) {
        setFailed();
        return;
    }

    uking::act::applyAnimDrivenMotionAndRotationToCharacterController(as_list, cc, 1.0f);
}

}  // namespace uking::action
