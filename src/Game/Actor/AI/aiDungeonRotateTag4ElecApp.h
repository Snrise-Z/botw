#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DungeonRotateTag4ElecApp : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DungeonRotateTag4ElecApp, ksys::act::ai::Ai)
public:
    explicit DungeonRotateTag4ElecApp(const InitArg& arg);
    ~DungeonRotateTag4ElecApp() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Clears the "Rotate0" flag of the drum and switches to the child that rotates the drum to
    /// mTargetAngle.
    void clearRotateFlagAndChangeToRotateChild();

    /// The index of the drum of the remains-electric dungeon that this AI controls (0, 1 or 2).
    // map_unit_param at offset 0x38
    const int* mCtrlDgnRemainsElectricBodyPart_m{};
    /// The initial rotation of the drum, in radians.
    // map_unit_param at offset 0x40
    const float* mInitDgnRotRad_m{};
    /// The rotation the drum is rotated to by the rotating child, in radians.
    f32 mTargetAngle{};  // 0x48
    /// The rotation state that the AI has already handled; see calc_.
    s32 mPrevRotateState{};  // 0x4c
    /// The rotation state of the drum: 0 means 0 degrees, 1 means 90 degrees, 2 means 180 degrees
    /// and 3 means -90 degrees.
    s32 mRotateState{-1};  // 0x50
};
KSYS_CHECK_SIZE_NX150(DungeonRotateTag4ElecApp, 0x58);

}  // namespace uking::ai
