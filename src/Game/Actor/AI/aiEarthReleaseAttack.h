#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace ksys::act {
class InstParamPack;
}

namespace uking::ai {

class EarthReleaseAttack : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EarthReleaseAttack, ksys::act::ai::Ai)
public:
    explicit EarthReleaseAttack(const InitArg& arg);
    ~EarthReleaseAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    void requestCreateEarthReleaseActor();
    void changeToPriorAction();
    virtual void addCreateParams(ksys::act::InstParamPack* params);

protected:
    // static_param at offset 0x38
    const int* mAttackPower_s{};
    // static_param at offset 0x40
    const float* mEnlargeTime_s{};
    // static_param at offset 0x48
    const float* mRange_s{};
    // static_param at offset 0x50
    const float* mScale_s{};
    // static_param at offset 0x58
    const bool* mUseAfterAction_s{};
    // static_param at offset 0x60
    sead::SafeString mEarthReleaseActorName_s{};
    // static_param at offset 0x70
    sead::SafeString mEarthReleasePartsName_s{};
    // 0x80
    ksys::act::BaseProcHandle mHandle;
};
KSYS_CHECK_SIZE_NX150(EarthReleaseAttack, 0x90);

}  // namespace uking::ai
