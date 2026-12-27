#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actAiParam.h"

namespace ksys::evt {

/// Runtime context for an event action.
///
/// Only the parts that are needed by the actions are modelled so far.
class ActionContext {
public:
    ActionContext();

    /// Clears the inline parameter pack before Action::setupParams fills it in.
    void resetParams();
    void reset();

    s32 mState;                              // 0x00
    sead::FixedSafeString<32> mActionName;   // 0x08
    s32 mClipIndex;                          // 0x40
    f32 mDuration;                           // 0x44
    u8 _48[0x8];                             // 0x48
    act::ai::InlineParamPack mInlineParams;  // 0x50
    u8 _a58[0xaf4 - 0xa58];                  // 0xa58
    u16 mFlags;                              // 0xaf4
};

}  // namespace ksys::evt
