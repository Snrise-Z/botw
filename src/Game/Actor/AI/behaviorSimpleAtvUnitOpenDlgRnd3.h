#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SimpleAtvUnitOpenDlgRnd3 : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SimpleAtvUnitOpenDlgRnd3, ksys::act::ai::Behavior)
public:
    explicit SimpleAtvUnitOpenDlgRnd3(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x88];
};
KSYS_CHECK_SIZE_NX150(SimpleAtvUnitOpenDlgRnd3, 0xb0);

}  // namespace uking::behavior
