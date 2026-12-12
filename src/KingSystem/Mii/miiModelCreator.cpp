#include "KingSystem/Mii/miiModelCreator.h"

#include "KingSystem/Mii/miiNetfp.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace ksys::mii {

sead::SafeArray<sead::SafeString, 4> s_rot_labels{{
    "肩(Clavicle_L/R)",
    "腕(Arm_1_L/R)",
    "脚(Leg_1_L/R:X)",
    "股(Leg_1_L/R:Y)",
}};

ModelCreator::~ModelCreator() {
    if (mModelHandle.requestedLoad())
        mModelHandle.unloadAndResetUnitFlag20000();

    delete mNetfp;

    if (mBntxHandle.requestedLoad())
        mBntxHandle.unloadAndResetUnitFlag20000();

    if (mConstructionInfo)
        delete mConstructionInfo;
}

SEAD_SINGLETON_DISPOSER_IMPL(ModelCreator)

}  // namespace ksys::mii
