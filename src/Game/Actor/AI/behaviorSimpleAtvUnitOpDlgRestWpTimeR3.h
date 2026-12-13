#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SimpleAtvUnitOpDlgRestWpTimeR3 : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SimpleAtvUnitOpDlgRestWpTimeR3, ksys::act::ai::Behavior)
public:
    explicit SimpleAtvUnitOpDlgRestWpTimeR3(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x98];
};
KSYS_CHECK_SIZE_NX150(SimpleAtvUnitOpDlgRestWpTimeR3, 0xc0);

}  // namespace uking::behavior
