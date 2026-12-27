#include "KingSystem/ActorSystem/AS/ASList.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/System/VFR.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelUnit.h"
#include "gsys/gsysPartialSkeletalAnmEx.h"

namespace ksys::as {

ASList::SequenceSet::SequenceSet() = default;

ASList::SequenceSet::~SequenceSet() {
    if (mPartialAnm) {
        delete mPartialAnm;
        mPartialAnm = nullptr;
    }
    mSequences.freeBuffer();
    mBoneMasks.freeBuffer();
}

void ASList::SequenceSet::resetSequences() {
    for (auto& sequence : mSequences)
        sequence.reset();
}

void ASList::SequenceSet::collectAnmBindTargets(AnmBindContext* context) {
    mBindWeight = 0.0f;
    for (auto& sequence : mSequences)
        sequence.collectAnmBindTargets(mPartialAnm, context);
}

bool ASList::SequenceSet::isMaterialAnmTarget() const {
    return mTargetType == 2;
}

bool ASList::SequenceSet::isBoneBound(const gsys::BoneAccessKey& key) const {
    if (!key.isValid())
        return false;
    if (!mPartialAnm)
        return true;
    return isBoneInMask(key.model_unit_index, key.bone_index) && !mBindFlagsPending;
}

void ASList::SequenceSet::accumulateAnimDrivenMotion(sead::Vector3f* move, sead::Vector3f* rot,
                                                     const gsys::BoneAccessKey& key) {
    if (!isBoneBound(key))
        return;
    for (auto& sequence : mSequences)
        sequence.accumulateAnimDrivenMotion(move, rot, key);
}

bool ASList::SequenceSet::isBoneInMask(s32 unit_index, s32 bone_index) const {
    return !mPartialAnm || mBoneMasks[unit_index].isOnBit(bone_index);
}

bool ASList::SequenceSet::updateTransition(f32 rate_all) {
    bool active = false;
    if (!(getProgress() >= 1.0f)) {
        f32 total_weight = 0.0f;
        f32 amount = 0.0f;
        for (const auto& sequence : mSequences) {
            if (!sequence.mAnimObj &&
                sead::Mathf::equalsEpsilon(sequence.getModelEffectAmount(), 1.0f))
                continue;

            const f32 weight = sequence.mWeight;
            amount += weight * sequence.getModelEffectAmount();
            total_weight += sequence.mWeight;
        }

        if (total_weight <= 0.0f)
            amount = 1.0f;
        else if (total_weight > 1.0f)
            amount /= total_weight;

        mTransition.update(amount * VFR::instance()->getDeltaFrame() * rate_all);
        active = !(getProgress() >= 1.0f);
    }

    if (mBindFlagsPending && !active)
        applyBindFlags(false);
    return active;
}

void ASList::SequenceSet::applyBindFlags(bool defer) {
    if (!mPartialAnm)
        return;

    if (defer) {
        mBindFlagsPending = true;
        return;
    }

    mBindFlagsPending = false;
    mPartialAnm->enumratePartialResultBone(mModel, &mBoneMasks);
}

void ASList::SequenceSet::resetBindFlags() {
    if (mPartialAnm)
        mPartialAnm->resetBindFlags();
}

void ASList::SequenceSet::setBindFlag(const gsys::BoneAccessKey& key,
                                      nn::g3d::AnimObj::BindFlag flag, bool recursible) {
    if (!mPartialAnm)
        return;

    const auto get_bone_name = [&] {
        const auto* unit = mModel->getUnits().unsafeAt(key.model_unit_index)->mModelUnit;
        return unit->getBoneName(key.bone_index);
    };
    if (recursible)
        mPartialAnm->setBindFlagRecursible(*mModel, get_bone_name(), flag);
    else
        mPartialAnm->setBindFlag(*mModel, get_bone_name(), flag);
}

}  // namespace ksys::as
