#pragma once

#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class CharacterController;
}

namespace uking::act {

/// Configures the ground probes used to determine an animal's support normal.
class AnimalSupportNormalCalculator {
public:
    struct Params {
        sead::Vector3f posteriorLimbOffset{0.0f, 0.0f, 0.0f};
        f32 rayCastLength = 2.5f;
        sead::Vector3f priorLimbOffset{0.0f, 0.0f, 0.0f};
        f32 priorRayCastLength = 2.0f;
        bool enabled = true;
    };
    KSYS_CHECK_SIZE_NX150(Params, 0x24);

    explicit AnimalSupportNormalCalculator(ksys::phys::CharacterController* controller);

    void enable() { mFlags.setBit(0); }
    void disable() { mFlags.resetBit(0); }
    void enableFrontRay() { mFlags.setBit(1); }
    void disableFrontRay() { mFlags.resetBit(1); }

private:
    friend bool setAnimalSupportNormalCalcParams(AnimalSupportNormalCalculator* calculator,
                                                 const Params& params);

    /* 0x00 */ ksys::phys::CharacterController* mController;
    /* 0x08 */ sead::Vector3f mPosteriorLimbOffset;
    /* 0x14 */ sead::Vector3f mPriorLimbOffset{0.0f, 0.0f, 0.0f};
    /* 0x20 */ f32 mRayCastLength{};
    /* 0x24 */ f32 mPriorRayCastLength{};
    /* 0x28 */ sead::BitFlag8 mFlags{};
};
KSYS_CHECK_SIZE_NX150(AnimalSupportNormalCalculator, 0x30);

/// Installs the ray parameters if the animal has a character controller.
bool setAnimalSupportNormalCalcParams(AnimalSupportNormalCalculator* calculator,
                                      const AnimalSupportNormalCalculator::Params& params);

}  // namespace uking::act
