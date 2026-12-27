#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class ActorFlagSetterAttensionNotice : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ActorFlagSetterAttensionNotice, ksys::act::ai::Behavior)
public:
    explicit ActorFlagSetterAttensionNotice(const InitArg& arg);
    ~ActorFlagSetterAttensionNotice() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const s32* mMode{};
    /* 0x30 */ const bool* mSetValue{};
};
KSYS_CHECK_SIZE_NX150(ActorFlagSetterAttensionNotice, 0x38);

}  // namespace uking::behavior
