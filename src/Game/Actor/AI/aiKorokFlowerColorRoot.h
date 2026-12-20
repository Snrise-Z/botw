#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::ai {

class KorokFlowerColorRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(KorokFlowerColorRoot, ksys::act::ai::Ai)
public:
    explicit KorokFlowerColorRoot(const InitArg& arg);
    ~KorokFlowerColorRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // map_unit_param at offset 0x38
    const int* mKorokFlowerColorNum_m{};
    /// Last observed value of Actor::checkBasicSig(), used to detect changes.
    bool mPrevBasicSig{};  // 0x40
    /* 0x48 */ eft::Effect mEffect{};
};
KSYS_CHECK_SIZE_NX150(KorokFlowerColorRoot, 0x68);

}  // namespace uking::ai
