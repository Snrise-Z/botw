#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class TwoBoneIk {
public:
    virtual ~TwoBoneIk();

    /// Releases the auxiliary bone handles before deleting the solver.
    void destroy();
    void setWeight(f32 weight);
    const sead::SafeString& getTipBoneName() const { return mKeyC.getName(); }

private:
    gsys::Model* mModel{};  // 0x08
    /// Reference direction used to determine how the chain bends when solving the IK.
    sead::Vector3f mBendDirection;  // 0x10
    gsys::BoneAccessKeyEx mKeyA;    // 0x20
    gsys::BoneAccessKeyEx mKeyB;    // 0x58
    gsys::BoneAccessKeyEx mKeyC;    // 0x90
};
KSYS_CHECK_SIZE_NX150(TwoBoneIk, 0xC8);

}  // namespace ksys::phys
