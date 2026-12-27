#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessHearingSensorParam.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class AwnHearingParamChange : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AwnHearingParamChange, ksys::act::ai::Behavior)
public:
    explicit AwnHearingParamChange(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const f32* mNoticeRatio{};
    /* 0x30 */ const f32* mWarnRatio{};
    /* 0x38 */ ksys::act::AwarenessHearingSensorParam mOriginalParam;
};
KSYS_CHECK_SIZE_NX150(AwnHearingParamChange, 0x58);

}  // namespace uking::behavior
