#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class BossBgm : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(BossBgm, ksys::act::ai::Behavior)
public:
    explicit BossBgm(const InitArg& arg);
    ~BossBgm() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const s32* mBossType = nullptr;
};
KSYS_CHECK_SIZE_NX150(BossBgm, 0x30);

}  // namespace uking::behavior
