#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionASController.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Turns the actor of the owning action towards its target.
/// Only the parts that are needed by the actions embedding a controller are modelled here; the
/// controller registers additional virtuals after the ASController ones. The layout is taken from
/// its constructor at 0x71002a6b28.
class TurnToTargetASController : public ASController {
    SEAD_RTTI_OVERRIDE(TurnToTargetASController, ASController)
public:
    explicit TurnToTargetASController(ksys::act::ai::ActionBase* owner);
    ~TurnToTargetASController() override = default;

    bool init(sead::Heap* heap) override;
    void enter(ksys::act::ai::InlineParamPack* params) override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    /// Writes the position the actor should turn towards to @a out.
    virtual void getTargetPos(sead::Vector3f* out);

protected:
    // static_param "AngSpd"
    /* 0x18 */ const f32* mAngSpd_s{};
    // static_param "IsJumpType"
    /* 0x20 */ const bool* mIsJumpType_s{};
    /// Never read or written by any decompiled function.
    /* 0x28 */ sead::SafeString _28{};
    /// Never read or written by any decompiled function.
    /* 0x38 */ sead::Vector3f _38{};
    /// Never read or written by any decompiled function.
    /* 0x44 */ u8 _44[0x18]{};
};
KSYS_CHECK_SIZE_NX150(TurnToTargetASController, 0x60);

}  // namespace uking::action
