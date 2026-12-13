#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class HitIceBlockBreak : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(HitIceBlockBreak, ksys::act::ai::Behavior)
public:
    explicit HitIceBlockBreak(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x18];
};
KSYS_CHECK_SIZE_NX150(HitIceBlockBreak, 0x40);

}  // namespace uking::behavior
