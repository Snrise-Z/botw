#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LynelEscapeFromTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LynelEscapeFromTarget, ksys::act::ai::Ai)
public:
    explicit LynelEscapeFromTarget(const InitArg& arg);
    ~LynelEscapeFromTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    /// Tries to find an escape position on the nav mesh, first in the direction away from the
    /// target and then with that direction rotated by 45 degrees to either side.
    bool tryCalcEscapePosWithRotations(sead::Vector3f* out);

    /// Casts a ray of length SpaceDist from @a from along @a dir and writes the position that is
    /// reached to @a out. Returns false if the nav mesh is blocked closer than MoveDistMin.
    [[gnu::noinline]] bool calcEscapePosAlongNavMesh(sead::Vector3f* out,
                                                     const sead::Vector3f& from,
                                                     const sead::Vector3f& dir);

    // static_param at offset 0x38
    const int* mKeepTime_s{};
    // static_param at offset 0x40
    const float* mSpaceDistMin_s{};
    // static_param at offset 0x48
    const float* mSpaceDist_s{};
    // static_param at offset 0x50
    const float* mMoveDistMin_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    // 0x60
    f32 mKeepTimer{};
    // 0x64
    s32 mKeepTimeMin{};
    // 0x68
    s32 mKeepTimeMax{};
};

KSYS_CHECK_SIZE_NX150(LynelEscapeFromTarget, 0x70);

}  // namespace uking::ai
