#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SimpleAtvUnitOpenSimpleDialog : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SimpleAtvUnitOpenSimpleDialog, ksys::act::ai::Behavior)
public:
    explicit SimpleAtvUnitOpenSimpleDialog(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;
    bool updateForPreDelete() override;

private:
    /* 0x28 */ u8 _28[0x60];
};
KSYS_CHECK_SIZE_NX150(SimpleAtvUnitOpenSimpleDialog, 0x88);

}  // namespace uking::behavior
