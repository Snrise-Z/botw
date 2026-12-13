#include "KingSystem/Physics/Rig/physTwoBoneIk.h"
#include <math/seadMathCalcCommon.h>
#include <math/seadQuat.h>
#include "KingSystem/Physics/Rig/physFootIk.h"

namespace ksys::phys {

TwoBoneIk::~TwoBoneIk() = default;

// NON_MATCHING: register allocation
void calcTipDirection(FootIk* foot, sead::Vector3f* out, const sead::Vector3f& dir) {
    const sead::Matrix34f& bone_matrix = *getBoneWorldMatrix(foot->mBoneAccessor);

    sead::Vector3f axis = foot->mAxis;
    axis.rotate(bone_matrix);
    sead::Vector3f other = foot->mOther;
    other.rotate(bone_matrix);

    const float sign = dir.dot(axis.cross(other)) < 0.0f ? -1.0f : 1.0f;

    sead::Vector3f tip_dir = (dir * sign).cross(axis);
    tip_dir.normalize();

    sead::Quatf rot;
    rot.setAxisAngle(axis, -foot->mTipAngle);

    sead::Matrix34f rot_matrix;
    rot_matrix.fromQuat(rot);
    tip_dir.rotate(rot_matrix);

    *out = tip_dir;
}

}  // namespace ksys::phys
