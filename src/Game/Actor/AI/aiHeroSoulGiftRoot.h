#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HeroSoulGiftRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HeroSoulGiftRoot, ksys::act::ai::Ai)
public:
    explicit HeroSoulGiftRoot(const InitArg& arg);
    ~HeroSoulGiftRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    virtual bool calcBaseMtx(sead::Matrix34f* mtx);
    virtual bool calcMtx(sead::Matrix34f* mtx);
    virtual void changeToExit();
    virtual bool canActivate();
    void sleepOrChangeToExit();

protected:
    bool handleMessage_(const ksys::Message& message) override;
    void storePlayerMtx();
    // static_param at offset 0x38
    const bool* mUseInitMtxForBasePos_s{};
    // static_param at offset 0x40
    const bool* mUseInitMtxForBaseRot_s{};
    // static_param at offset 0x48
    const sead::Vector3f* mPosOffset_s{};
    // static_param at offset 0x50
    const sead::Vector3f* mRotOffset_s{};
    // 0x58
    sead::Matrix34f mInitMtx = sead::Matrix34f::ident;
    // 0x88
    bool mShouldChangeToExit = false;
};
KSYS_CHECK_SIZE_NX150(HeroSoulGiftRoot, 0x90);

}  // namespace uking::ai
