#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class DestPlayerWarpBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DestPlayerWarpBase, ksys::act::ai::Action)
public:
    explicit DestPlayerWarpBase(const InitArg& arg);
    ~DestPlayerWarpBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Builds the matrix describing the warp destination. The base implementation is a no-op;
    /// derived actions override it to fill in the destination.
    virtual void calcWarpDestMtx();
    /// Returns whether the warp destination is valid.
    virtual bool isWarpDestValid();
    /// Returns whether the player's save position may be updated at @a pos.
    virtual bool canUpdateSavePos(const sead::Vector3f& pos);
    /// Stores @a pos and @a angle as the position to restart at.
    virtual void setRestartPos(sead::Vector3f& pos, f32 angle);
    /// Stores @a pos and @a angle as the player's save position.
    virtual void setPlayerSavePos(const sead::Vector3f& pos, f32 angle);

    sead::Matrix34f mWarpDestMtx;  // 0x1c
    sead::Vector3f mPlayerScale;   // 0x4c
    /// Set on the first calc_ after enter_ so that the warp logic only runs from the next frame.
    bool mWaitOneFrame;  // 0x58
    /// Set once setRestartPos() has stored the restart position.
    bool mIsRestartPosSet;  // 0x59
    f32 mTimer;             // 0x5c
};
KSYS_CHECK_SIZE_NX150(DestPlayerWarpBase, 0x60);

}  // namespace uking::action
