#include "gsys/gsysModel.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "gsys/gsysModelUnit.h"

namespace gsys {

Model::CreateArg::CreateArg()
    : mModelUnitNum(0x40), mNumViews(1), mCreateFlags(0x01010101), mUserData(0) {}

void Model::calcBoundAABB(sead::BoundBox3f* aabb, bool flag) const {
    aabb->setUndef();

    for (ModelInfo& info : mUnitUpdateOrder) {
        ModelUnit* unit = info.mModelUnit;
        if (unit->mVisibilityMask.isZero())
            continue;

        const auto* type_info = getModelUnitTypeInfo();
        if (unit == nullptr || !unit->checkDerivedRuntimeTypeInfo(type_info))
            continue;

        sead::BoundBox3f box;
        unit->calcBoundAABB(&box, flag);

        if (aabb->mMin.x > box.mMin.x)
            aabb->mMin.x = box.mMin.x;
        if (aabb->mMin.y > box.mMin.y)
            aabb->mMin.y = box.mMin.y;
        if (aabb->mMin.z > box.mMin.z)
            aabb->mMin.z = box.mMin.z;
        if (aabb->mMax.x < box.mMax.x)
            aabb->mMax.x = box.mMax.x;
        if (aabb->mMax.y < box.mMax.y)
            aabb->mMax.y = box.mMax.y;
        if (aabb->mMax.z < box.mMax.z)
            aabb->mMax.z = box.mMax.z;
    }
}

}  // namespace gsys
