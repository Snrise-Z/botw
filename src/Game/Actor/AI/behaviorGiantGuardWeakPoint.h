#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class GiantGuardWeakPoint : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GiantGuardWeakPoint, ksys::act::ai::Behavior)
public:
    explicit GiantGuardWeakPoint(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x118];
};
KSYS_CHECK_SIZE_NX150(GiantGuardWeakPoint, 0x140);

}  // namespace uking::behavior
