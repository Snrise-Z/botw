#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class BeastGanonBgmCtrl : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(BeastGanonBgmCtrl, ksys::act::ai::Behavior)
public:
    explicit BeastGanonBgmCtrl(const InitArg& arg);

    bool hasUpdateForPreDeleteCb() override;
    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;
    bool updateForPreDelete() override;

private:
    /* 0x28 */ const s32* mLevel = nullptr;
    /* 0x30 */ bool mLevelProcessed = false;
};
KSYS_CHECK_SIZE_NX150(BeastGanonBgmCtrl, 0x38);

}  // namespace uking::behavior
