#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::action {

class MoonMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(MoonMove, ksys::act::ai::Action)
public:
    explicit MoonMove(const InitArg& arg);
    ~MoonMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Whether the BloodyMoon effect whose handles are stored in mEffect is currently alive.
    bool mIsBloodyMoonEffectActive;  // 0x1c
    /// The handles of the BloodyMoon effect emitted by calc_.
    eft::Effect mEffect;  // 0x20
};
KSYS_CHECK_SIZE_NX150(MoonMove, 0x40);

}  // namespace uking::action
