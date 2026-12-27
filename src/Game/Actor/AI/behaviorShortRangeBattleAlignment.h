#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class ShortRangeBattleAlignment : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ShortRangeBattleAlignment, ksys::act::ai::Behavior)
public:
    explicit ShortRangeBattleAlignment(const InitArg& arg);

    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const s32* mMode{};
    /* 0x30 */ const f32* mOffsetY{};
};
KSYS_CHECK_SIZE_NX150(ShortRangeBattleAlignment, 0x38);

}  // namespace uking::behavior
