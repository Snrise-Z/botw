#include "Game/Actor/AI/aiKeepBackSelect.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

KeepBackSelect::KeepBackSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

KeepBackSelect::~KeepBackSelect() = default;

bool KeepBackSelect::init_(sead::Heap* heap) {
    if (!mNodeName_s.isEmpty()) {
        auto* model = getActor()->getModel();
        mBoneKey.search(model, mNodeName_s);
    }
    return true;
}

void KeepBackSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 keepTime = *mKeepTime_s;
    mKeepTimeMin = keepTime;
    mKeepTimeMax = keepTime;
    mTimer = static_cast<f32>(keepTime);
    changeChild("角度内", params);
}

void KeepBackSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: pure codegen difference. The compiler keeps the address of mTimer in a local
// temporary across the target check and schedules the random range computation slightly
// differently; the arithmetic and control flow are identical.
void KeepBackSelect::calc_() {
    if (isCurrentChild("角度内")) {
        if (isTargetOutsideFrontCone()) {
            ksys::Timer::update(&mTimer, -1.0f);
        } else if (mKeepTimeMax != mKeepTimeMin) {
            mTimer = static_cast<f32>(
                sead::GlobalRandom::instance()->getS32Range(mKeepTimeMin, mKeepTimeMax));
        }
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (mKeepTimeMax != mKeepTimeMin) {
            mTimer = static_cast<f32>(
                sead::GlobalRandom::instance()->getS32Range(mKeepTimeMin, mKeepTimeMax));
        }
        changeChild("角度内");
    } else if (child->isChangeable()) {
        if (isCurrentChild("角度内") && mTimer <= 0.0f)
            changeChild("角度外");
    }
}

// NON_MATCHING: pure codegen difference. The bone matrix transform, the XZ normalisation and the
// BaseAxis selection are scheduled and allocated differently, and the range checks for BaseAxis
// are emitted in the equivalent opposite-branch form; the computed values are identical.
bool KeepBackSelect::isTargetOutsideFrontCone() {
    auto* model = getActor()->getModel();

    sead::Vector3f base;
    if (model != nullptr && !mNodeName_s.isEmpty()) {
        const gsys::BoneAccessKey& key = mBoneKey.getKey();
        sead::Matrix34f bone_mtx;
        model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(&bone_mtx,
                                                                                key.bone_index);
        base = *mLocalOffset_s;
        base.mul(bone_mtx);
    } else {
        base = getActor()->getMtx().getTranslation();
    }

    const sead::Vector3f* target = getEnemyTargetPos(getActor());
    sead::Vector3f to_target;
    to_target.x = target->x - base.x;
    to_target.z = target->z - base.z;
    if (*mXZOnly_s) {
        to_target.y = 0.0f;
        to_target.normalize();
    } else {
        to_target.y = target->y - base.y;
    }

    sead::Vector3f axis;
    if (model != nullptr && !mNodeName_s.isEmpty()) {
        const gsys::BoneAccessKey& key = mBoneKey.getKey();
        sead::Matrix34f bone_mtx;
        model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(&bone_mtx,
                                                                                key.bone_index);
        const s32 base_axis = *mBaseAxis_s;
        if (base_axis < 3)
            axis = bone_mtx.getBase(base_axis);
        else if (base_axis - 3 < 3)
            axis = -bone_mtx.getBase(base_axis);
        else
            axis = getActor()->getMtx().getBase(2);
    } else {
        axis = getActor()->getMtx().getBase(2);
    }

    if (*mXZOnly_s) {
        axis.y = 0.0f;
        axis.normalize();
    }

    return to_target.dot(axis) < sead::Mathf::cos(*mBackAngle_s);
}

void KeepBackSelect::loadParams_() {
    getStaticParam(&mKeepTime_s, "KeepTime");
    getStaticParam(&mBaseAxis_s, "BaseAxis");
    getStaticParam(&mBackAngle_s, "BackAngle");
    getStaticParam(&mXZOnly_s, "XZOnly");
    getStaticParam(&mNodeName_s, "NodeName");
    getStaticParam(&mLocalOffset_s, "LocalOffset");
}

}  // namespace uking::ai
