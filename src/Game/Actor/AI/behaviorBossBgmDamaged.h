#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class BossBgmDamaged : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(BossBgmDamaged, ksys::act::ai::Behavior)
public:
    explicit BossBgmDamaged(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void onChangeChild() override;

private:
    /* 0x28 */ const s32* mDieType = nullptr;
};
KSYS_CHECK_SIZE_NX150(BossBgmDamaged, 0x30);

}  // namespace uking::behavior
