#include "Game/Actor/Action/actionForkSetJustAvoidFromBone.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitUtil.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

ForkSetJustAvoidFromBone::ForkSetJustAvoidFromBone(const InitArg& arg) : ForkSetJustAvoid(arg) {}

// The name strings are destroyed before the base destructor as in the original. sead::SafeString
// has a no-op destructor, so without these calls the compiler would skip the member destruction
// (and the vtable store that accompanies it).
ForkSetJustAvoidFromBone::~ForkSetJustAvoidFromBone() {
    using sead::SafeString;
    mTransBaseBoneName_s.~SafeString();
    mRotBaseBoneName_s.~SafeString();
}

bool ForkSetJustAvoidFromBone::init_(sead::Heap* heap) {
    return ForkSetJustAvoid::init_(heap);
}

void ForkSetJustAvoidFromBone::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkSetJustAvoid::enter_(params);
}

void ForkSetJustAvoidFromBone::leave_() {
    ForkSetJustAvoid::leave_();
}

void ForkSetJustAvoidFromBone::loadParams_() {
    ForkSetJustAvoid::loadParams_();
    getStaticParam(&mTransBaseBoneName_s, "TransBaseBoneName");
    getStaticParam(&mRotBaseBoneName_s, "RotBaseBoneName");
    getStaticParam(&mBaseDir_s, "BaseDir");
}

void ForkSetJustAvoidFromBone::calc_() {
    ForkSetJustAvoid::calc_();
}

// NON_MATCHING: the register allocation and instruction scheduling of the bone transform, the
// normalisation and the final matrix build differ; the vectors and matrix produced are identical.
// Codegen only.
void ForkSetJustAvoidFromBone::calcJustAvoidMtx(sead::Matrix34f* mtx) {
    auto* model = mActor->getModel();
    if (!model) {
        *mtx = mActor->getMtx();
        return;
    }

    sead::Matrix34f bone_mtx;
    sead::Vector3f forward;
    if (!mRotBaseBoneName_s.isEmpty()) {
        const gsys::BoneAccessKey key =
            sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(mRotBaseBoneName_s));
        if (key.isValid()) {
            model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(&bone_mtx,
                                                                                    key.bone_index);
            forward = *mBaseDir_s;
            forward.rotate(bone_mtx);
        } else {
            forward = mActor->getMtx().getBase(2);
        }
    } else {
        forward = mActor->getMtx().getBase(2);
    }
    forward.normalize();

    sead::Vector3f pos;
    if (!mTransBaseBoneName_s.isEmpty()) {
        const gsys::BoneAccessKey key =
            sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(mTransBaseBoneName_s));
        if (key.isValid()) {
            model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(&bone_mtx,
                                                                                    key.bone_index);
            pos = bone_mtx.getTranslation();
        } else {
            pos = mActor->getMtx().getTranslation();
        }
    } else {
        pos = mActor->getMtx().getTranslation();
    }

    ksys::util::makeMtxFromForwardAndUp(mtx, forward, sead::Vector3f::ey, pos);
}

}  // namespace uking::action
