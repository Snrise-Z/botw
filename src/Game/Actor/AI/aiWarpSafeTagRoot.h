#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::ai {

class WarpSafeTagRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WarpSafeTagRoot, ksys::act::ai::Ai)
public:
    explicit WarpSafeTagRoot(const InitArg& arg);
    ~WarpSafeTagRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Level of the warp mist; chases 0 while the mist is off and 1 while it is on.
    ksys::VFRValue mMistLevel;  // 0x38
    /// The "MayoiReturnFog" effect emitted while the mist is on.
    eft::Effect mFogEffect;  // 0x48
    /// Set once the mist level reached 1 while the environment accepts the mist.
    bool mIsMistActive;  // 0x68
    /// 0 while no fog effect has been emitted, 1 once it has been emitted.
    u8 mFogEffectState;  // 0x69
    /// Set while this AI has turned the environment's warp mist flag on.
    bool mHasSetEnvMistFlag;  // 0x6a
};
KSYS_CHECK_SIZE_NX150(WarpSafeTagRoot, 0x70);

}  // namespace uking::ai
