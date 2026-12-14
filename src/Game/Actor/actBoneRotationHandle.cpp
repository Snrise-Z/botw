#include "Game/Actor/actBoneRotationHandle.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include "KingSystem/Utils/MathUtil.h"

namespace uking::act {

BoneRotationHandle::BoneRotationHandle() = default;

BoneRotationHandle::~BoneRotationHandle() = default;

void BoneRotationHandle::setName(const sead::SafeString& name) {
    if (mIsBound)
        return;

    mName = name;
    mKey.getKey().reset();
}

bool BoneRotationHandle::search(const gsys::Model* model) {
    mKey.search(model, mName);

    if (!mKey.getKey().isValid())
        return false;

    mIsRotationSaved = false;
    return true;
}

// NON_MATCHING: identical logic, but the compiler scheduled the floating-point matrix product
// differently, chose different stack slots for the temporaries and generated a more compact
// element-wise copy of the saved rotation.
void BoneRotationHandle::applyAxesFromSaved(gsys::Model* model) {
    const gsys::BoneAccessKey& key = mKey.getKey();

    if (!mIsRotationSaved) {
        sead::Matrix34f mtx;
        model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(&mtx,
                                                                                key.bone_index);
        mSavedRotation = sead::Matrix33f(mtx);
        mIsRotationSaved = true;
        return;
    }

    sead::Matrix34f bone_mtx;
    model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(&bone_mtx,
                                                                            key.bone_index);

    sead::Matrix33f bone_rot(bone_mtx);

    sead::Vector3f rotation;
    ksys::util::getMtxRotationVec(&rotation, bone_rot, mSavedRotation, sead::Vector3f::ey);

    if (!(mAxisMask & 1))
        rotation.x = 0.0f;
    if (!(mAxisMask & 2))
        rotation.y = 0.0f;
    if (!(mAxisMask & 4))
        rotation.z = 0.0f;

    sead::Matrix33f rot;
    rot.makeR(rotation);

    sead::Matrix33f combined;
    combined.setMul(rot, sead::Matrix33f(bone_mtx));

    model->setBoneWorldMatrix(key, sead::Matrix34f(combined, bone_mtx.getTranslation()));
}

}  // namespace uking::act
