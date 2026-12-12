#pragma once

#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::eft {

class OneTimeEffectLocaterAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(OneTimeEffectLocaterAction, ksys::act::ai::Action)
public:
    explicit OneTimeEffectLocaterAction(const InitArg& arg);
    ~OneTimeEffectLocaterAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // TODO: port the real locate/emit logic; kept so the vtable points at this class's override.
    void calc_() override;

    bool mLocated = false;             // 0x1c
    xlink2::HandleELink mELinkHandle;  // 0x20
    xlink2::HandleSLink mSLinkHandle;  // 0x30
};

}  // namespace ksys::eft
