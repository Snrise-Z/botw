#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class RequestEventResident : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(RequestEventResident, ksys::act::ai::Behavior)
public:
    explicit RequestEventResident(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x1f0];
};
KSYS_CHECK_SIZE_NX150(RequestEventResident, 0x218);

}  // namespace uking::behavior
