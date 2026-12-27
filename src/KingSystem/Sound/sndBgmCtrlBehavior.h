#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class BgmCtrlBehavior : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(BgmCtrlBehavior, ksys::act::ai::Behavior)
public:
    explicit BgmCtrlBehavior(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    const f32* mFadeTime = nullptr;
    sead::SafeString mCtrlType;
    sead::SafeString mBgmName;
};
KSYS_CHECK_SIZE_NX150(BgmCtrlBehavior, 0x50);

}  // namespace ksys::snd
