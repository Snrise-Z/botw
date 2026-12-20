#pragma once

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Hides a demo actor: enter_() flags it as invisible, puts its XLink effects to sleep and attaches
/// its AS list to the "Root" bone; leave_() undoes all of that (see DemoVisibleOn for the action
/// that only makes the actor visible again).
class DemoVisibleOff : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DemoVisibleOff, ksys::act::ai::Action)
public:
    explicit DemoVisibleOff(const InitArg& arg);
    ~DemoVisibleOff() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

protected:
    /// Name of the bone the AS list is attached to. The decompiled methods always use the literal
    /// "Root" and never read this member.
    /* 0x20 */ sead::FixedSafeString<32> mBoneName{};
};
KSYS_CHECK_SIZE_NX150(DemoVisibleOff, 0x58);

}  // namespace uking::action
