#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RemainsRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RemainsRoot, ksys::act::ai::Ai)
public:
    explicit RemainsRoot(const InitArg& arg);
    ~RemainsRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    bool reenter_(ksys::act::ai::ActionBase* other, bool x) override;

    virtual void setupRailMove();
    virtual void updateChildAction(bool onEnter);
    virtual void changeToNormalAction();

protected:
    // static_param at offset 0x38
    const int* mRemainsTypeID_s{};
    // static_param at offset 0x40
    const bool* mIsAllowRotAxisX_s{};
    // 0x48
    bool mIsMainField{};
    // 0x49
    bool mIsFar{};
};

KSYS_CHECK_SIZE_NX150(RemainsRoot, 0x50);

}  // namespace uking::ai
