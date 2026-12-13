#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SetAllNoDamageDCCallback : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetAllNoDamageDCCallback, ksys::act::ai::Behavior)
public:
    explicit SetAllNoDamageDCCallback(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x30];
};
KSYS_CHECK_SIZE_NX150(SetAllNoDamageDCCallback, 0x58);

}  // namespace uking::behavior
