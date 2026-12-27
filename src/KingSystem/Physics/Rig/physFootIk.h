#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

namespace ksys::phys {

/// Returns the world matrix of the bone used by the given bone accessor.
// 0x0000007100f74e8c
const sead::Matrix34f* getBoneWorldMatrix(const void* bone_accessor);

/// State used to control the orientation of a foot during foot IK.
class FootIk {
public:
    friend void calcTipDirection(FootIk* foot, sead::Vector3f* out, const sead::Vector3f& dir);

private:
    u8 _00[8];                    // 0x00
    const void* mBoneAccessor{};  // 0x08
    sead::Vector3f mOther;        // 0x10
    sead::Vector3f mAxis;         // 0x1c
    u8 _28[0x30 - 0x28];          // 0x28
    float mTipAngle{};            // 0x30
    u8 _34[0xdc - 0x34];          // 0x34
};

void destroyFootIk(FootIk* foot);

/// Computes the direction the tip of a foot should point in.
// 0x0000007100f72900
void calcTipDirection(FootIk* foot, sead::Vector3f* out, const sead::Vector3f& dir);

}  // namespace ksys::phys
