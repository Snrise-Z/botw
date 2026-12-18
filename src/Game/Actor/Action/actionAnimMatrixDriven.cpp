#include "Game/Actor/Action/actionAnimMatrixDriven.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelUnit.h"

namespace uking::action {

AnimMatrixDriven::AnimMatrixDriven(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AnimMatrixDriven::~AnimMatrixDriven() = default;

bool AnimMatrixDriven::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AnimMatrixDriven::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsBoneAttached = false;

    if (*mIsChangeable_d)
        mFlags.set(Flag::Changeable);
    else
        mFlags.reset(Flag::Changeable);

    auto* as_list = mActor->getASList();
    if (!as_list) {
        setFailed();
        return;
    }

    playAS(mASName_d.cstr(), *mIsIgnoreSame_d, *mASSlot_d, *mSequenceBank_d, -1.0f);

    if (*mStartFrame_d >= 0.0f) {
        mActor->getASList()->invokeSequenceFunction(*mASSlot_d, *mSequenceBank_d,
                                                    &ksys::as::Sequence::setFrame, *mStartFrame_d);
    }

    // Look up the bone the AS list is currently attached to.
    sead::SafeString current_bone_name("");
    if (as_list->mBoneIndex != -1 && as_list->mBoneIndex2 != -1) {
        current_bone_name =
            mActor->getModel()->getUnits()[as_list->mBoneIndex]->mModelUnit->getBoneName(
                as_list->mBoneIndex2);
    }

    // The anim-driven motion has to be relative to the root bone.
    if (current_bone_name != "Root") {
        as_list->setBone("Root");
        mIsBoneAttached = true;

        if (!as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::isPlaying) ||
            as_list->mBoneIndex == -1 || as_list->mBoneIndex2 == -1) {
            setFailed();
            return;
        }
    }

    mNeedsWarp = true;
}

void AnimMatrixDriven::leave_() {
    if (!mIsBoneAttached)
        return;

    mIsBoneAttached = false;
    mActor->getASList()->resetBone();
}

void AnimMatrixDriven::loadParams_() {
    getDynamicParam(&mASSlot_d, "ASSlot");
    getDynamicParam(&mSequenceBank_d, "SequenceBank");
    getDynamicParam(&mStartFrame_d, "StartFrame");
    getDynamicParam(&mIsIgnoreSame_d, "IsIgnoreSame");
    getDynamicParam(&mIsChangeable_d, "IsChangeable");
    getDynamicParam(&mASName_d, "ASName");
}

// NON_MATCHING: same code; only the instruction scheduling and the register allocation of the two
// grid-snap computations differ, the original evaluates both sign selections before converting the
// absolute values to integers.
void AnimMatrixDriven::calc_() {
    auto* as_list = mActor->getASList();
    if (!as_list || as_list->mBoneIndex == -1 || as_list->mBoneIndex2 == -1) {
        setFailed();
        return;
    }

    as_list->updateAnmBindTargets(false);
    as_list->applyAnimationToModel(0, false);
    as_list->updateMatrixFromBoneAndResetBone();

    sead::Matrix34f mtx;
    mtx = as_list->mMatrix;

    // Snap the actor's position to the centre of the 1000-unit grid cell it lies in before adding
    // it to the matrix, so that the anim-driven matrix does not drift away from the actor. Only
    // the X and Z components are snapped, so the Y offset is always zero.
    const ksys::map::Object* map_object = mActor->getMapObject();
    const f32 pos_x = map_object ? map_object->getTranslate().x : mActor->getMtx().m[0][3];
    const f32 pos_z = map_object ? map_object->getTranslate().z : mActor->getMtx().m[2][3];

    mtx.m[0][3] += (pos_x >= 0.0f ? 1.0f : -1.0f) *
                   (sead::Mathf::floor(sead::Mathf::abs(pos_x) / 1000.0f) * 1000.0f + 500.0f);
    mtx.m[1][3] += 0.0f;
    mtx.m[2][3] += (pos_z >= 0.0f ? 1.0f : -1.0f) *
                   (sead::Mathf::floor(sead::Mathf::abs(pos_z) / 1000.0f) * 1000.0f + 500.0f);

    if (mNeedsWarp) {
        mNeedsWarp = false;
        mActor->actorPhysicsSetFlag2();

        if (auto* cc = mActor->getCharacterController()) {
            cc->setMtxForWarp(mtx);
        } else if (auto* body = mActor->getMainBody()) {
            body->setTransform(mtx, ksys::phys::PropagateToLinkedMotions{true});
        } else {
            mActor->setMtxAndFlag(mtx);
        }
    } else {
        if (auto* cc = mActor->getCharacterController()) {
            cc->setMtxForMove(mtx);
        } else if (auto* body = mActor->getMainBody()) {
            body->changePositionAndRotation(mtx, sead::Mathf::epsilon());
        } else {
            mActor->setMtxAndFlag(mtx);
        }
    }

    if (mASName_d == as_list->getCurrentASName(0, 0)) {
        if (isFinishedAS(0, 0))
            setFinished();
    }
}

}  // namespace uking::action
