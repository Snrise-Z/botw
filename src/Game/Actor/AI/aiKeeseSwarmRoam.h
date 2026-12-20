#pragma once

#include <container/seadSafeArray.h>

#include "Game/Actor/AI/aiCircleMove.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class KeeseSwarmRoam : public CircleMove {
    SEAD_RTTI_OVERRIDE(KeeseSwarmRoam, CircleMove)
public:
    explicit KeeseSwarmRoam(const InitArg& arg);
    ~KeeseSwarmRoam() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void getCenterPos(sead::Vector3f* pos) override;
    void calcCirclePos(f32 angle, f32 radius, sead::Vector3f* pos) override;

protected:
    void calc_() override;

    /// @returns the height offset for @a angle, interpolating between the two table entries
    /// closest to it.
    f32 interpolateTableByAngle(f32 angle) const;
    /// Adds the weight of @a angle to the two table entries closest to it, then relaxes the
    /// table so that neighbouring entries are at most 2 units apart.
    void updateTableByAngle(f32 angle);

    // dynamic_param at offset 0x60
    sead::Vector3f* mCentralPos_d{};
    /// Height offsets around the circle; there is one entry every tenth of a full turn.
    // 0x68
    sead::SafeArray<f32, 10> mHeightOffsetTable{};
};
KSYS_CHECK_SIZE_NX150(KeeseSwarmRoam, 0x90);

}  // namespace uking::ai
