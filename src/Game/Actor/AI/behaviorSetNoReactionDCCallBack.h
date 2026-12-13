#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SetNoReactionDCCallBack : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetNoReactionDCCallBack, ksys::act::ai::Behavior)
public:
    explicit SetNoReactionDCCallBack(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x30];
};
KSYS_CHECK_SIZE_NX150(SetNoReactionDCCallBack, 0x58);

}  // namespace uking::behavior
