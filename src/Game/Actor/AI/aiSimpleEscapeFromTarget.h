#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SimpleEscapeFromTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SimpleEscapeFromTarget, ksys::act::ai::Ai)
public:
    explicit SimpleEscapeFromTarget(const InitArg& arg);
    ~SimpleEscapeFromTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    /// Changes to the backward movement child, or reports that no escape position was found.
    void changeToBackwardMove();
    /// Searches for an escape position around the actor, starting in the direction of the target
    /// and then trying that direction rotated by a few small angles. The position that is found is
    /// written to @a dest_pos; returns whether one was found.
    bool calcEscapeDestPos(sead::Vector3f* dest_pos);
    /// Returns whether the target position is more than SpaceDist away on the horizontal plane.
    bool isFarFromTargetPosXZ() const;

    /// Called when no escape position could be found. Marks the action as failed by default.
    virtual bool onEscapeDestNotFound();
    /// Finishes the action as finished when @a finished is set, or as failed otherwise.
    virtual void finishWithResult(bool finished);
    /// Writes the horizontal, normalised direction from the actor to the target position to @a dir.
    virtual void calcEscapeDir(sead::Vector3f* dir);
    /// Recomputes the escape position and stores it in the child's TargetPos dynamic parameter.
    virtual void updateEscapeTargetPos();
    /// Rotates @a dir around the Y axis; @a step selects the angle that is applied.
    virtual void rotateEscapeDir(sead::Vector3f* dir, s32 step);
    /// Returns whether the point SpaceDist away from the actor along @a dir can be reached on the
    /// nav mesh.
    virtual bool isEscapeDirReachable(const sead::Vector3f& dir);

    // static_param at offset 0x38
    const int* mKeepTime_s{};
    // static_param at offset 0x40
    const int* mWeaponIdx_s{};
    // static_param at offset 0x48
    const float* mSpaceDist_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // 0x58
    f32 mKeepTimer{};
    // 0x5c
    s32 mKeepTimeMin{};
    // 0x60
    s32 mKeepTimeMax{};
};

KSYS_CHECK_SIZE_NX150(SimpleEscapeFromTarget, 0x68);

}  // namespace uking::ai
