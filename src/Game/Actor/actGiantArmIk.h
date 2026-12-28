#pragma once

#include <container/seadSafeArray.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Physics/Rig/physFootIk.h"
#include "KingSystem/Physics/Rig/physIkControllerBase.h"
#include "KingSystem/Physics/Rig/physTwoBoneIk.h"

namespace uking::act {

/// Adjusts the giant's punch targets and aligns the wrists to the ground.
class GiantArmIk : public ksys::phys::IkControllerBase {
    SEAD_RTTI_OVERRIDE(GiantArmIk, ksys::phys::IkControllerBase)

public:
    ~GiantArmIk() override;

    void clearRightArmFlags() { mArms[1].flags.makeAllZero(); }

private:
    struct Arm {
        ~Arm() {
            if (armIk) {
                armIk->destroy();
                armIk = nullptr;
            }
            if (wristIk) {
                ksys::phys::destroyFootIk(wristIk);
                wristIk = nullptr;
            }
        }

        /* 0x00 */ sead::BitFlag8 flags{};
        /* 0x04 */ s32 targetMode = 0;
        /* 0x08 */ s32 wristRotationMode = 0;
        /* 0x0c */ f32 positionWeight = 0.0f;
        /* 0x10 */ sead::Vector3f groundNormal{0.0f, 1.0f, 0.0f};
        /* 0x1c */ f32 rotationWeight = 0.0f;
        /* 0x20 */ ksys::phys::TwoBoneIk* armIk = nullptr;
        /* 0x28 */ ksys::phys::FootIk* wristIk = nullptr;
        /* 0x30 */ sead::Vector3f target{0.0f, 0.0f, 0.0f};
        /* 0x3c */ sead::Vector3f referencePos{0.0f, 0.0f, 0.0f};
        /* 0x48 */ sead::Vector3f adjustedTarget{0.0f, 0.0f, 0.0f};
    };
    KSYS_CHECK_SIZE_NX150(Arm, 0x58);

    GiantArmIk() : IkControllerBase(0) {}
    void reset() override;
    void calc(const sead::Matrix34f& mtx, bool on_ground, f32 speed,
              ksys::phys::SystemGroupHandler* group_handler) override;

    /* 0x40 */ sead::SafeArray<Arm, 2> mArms;
};
KSYS_CHECK_SIZE_NX150(GiantArmIk, 0xf0);

}  // namespace uking::act
