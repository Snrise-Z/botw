#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace aal {
class Shape;
}

namespace ksys::phys {
class BoxRigidBody;
class CylinderWaterRigidBody;
}  // namespace ksys::phys

namespace uking::ai {

class BoxWaterRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BoxWaterRoot, ksys::act::ai::Ai)
public:
    explicit BoxWaterRoot(const InitArg& arg);
    ~BoxWaterRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void updateWaterBodies();

    // Bodies and shapes created in init_().
    ksys::phys::CylinderWaterRigidBody* mWaterfallCylinder = nullptr;  // 0x38
    ksys::phys::BoxRigidBody* mWaterfallBox = nullptr;                 // 0x40
    ksys::phys::BoxRigidBody* mWaterfallBoxSub = nullptr;              // 0x48
    aal::Shape* mWaterShape = nullptr;                                 // 0x50
    aal::Shape* mWaterfallShape = nullptr;                             // 0x58
    void* _60 = nullptr;                                               // 0x60
    u32 _68 = 0;                                                       // 0x68
    u32 _6c;                                                           // 0x6c
    // map_unit_param at offset 0x70
    const int* mWaterMaterial_m{};
    // map_unit_param at offset 0x78
    const float* mFlowSpeedFactor_m{};
    // map_unit_param at offset 0x80
    const float* mWaterfallRadius_m{};
    // map_unit_param at offset 0x88
    const float* mWaterfallLength_m{};
    // map_unit_param at offset 0x90
    const float* mWaterfallThickness_m{};
    // map_unit_param at offset 0x98
    const float* mWaterfallAngle_m{};
    // map_unit_param at offset 0xa0
    const int* mSoundInDoorType_m{};
};

}  // namespace uking::ai
