#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class OnTrgGuardOffTargetXLinkCreate : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(OnTrgGuardOffTargetXLinkCreate, ksys::act::ai::Behavior)
public:
    explicit OnTrgGuardOffTargetXLinkCreate(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x10];
};
KSYS_CHECK_SIZE_NX150(OnTrgGuardOffTargetXLinkCreate, 0x38);

}  // namespace uking::behavior
