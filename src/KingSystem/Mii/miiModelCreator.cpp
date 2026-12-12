#include "KingSystem/Mii/miiModelCreator.h"

namespace ksys::mii {

sead::SafeArray<sead::SafeString, 4> s_rot_labels{{
    "肩(Clavicle_L/R)",
    "腕(Arm_1_L/R)",
    "脚(Leg_1_L/R:X)",
    "股(Leg_1_L/R:Y)",
}};

ModelCreator* ModelCreator::sInstance = nullptr;
ModelCreator::SingletonDisposer_* ModelCreator::SingletonDisposer_::sStaticDisposer = nullptr;

// Hand-written expansion of SEAD_SINGLETON_DISPOSER_IMPL: the macro would also define
// createInstance/deleteInstance, which are not decompiled yet.
ModelCreator::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~ModelCreator();
        sInstance = nullptr;
    }
}

}  // namespace ksys::mii
