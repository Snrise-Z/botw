#pragma once

#include "Game/Actor/Action/actionActionWithAS.h"
#include "Game/Actor/actASEvents.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SeqPunchByASEvent : public ActionWithAS {
    SEAD_RTTI_OVERRIDE(SeqPunchByASEvent, ActionWithAS)
public:
    explicit SeqPunchByASEvent(const InitArg& arg);
    ~SeqPunchByASEvent() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual int getAttackAttr();
    virtual int getAttackPower();

    // static_param at offset 0x30
    const int* mAttackIntensity_s{};
    // static_param at offset 0x38
    const bool* mIsHammer_s{};
    // static_param at offset 0x40
    sead::SafeString mASName_s{};
    // 0x50
    uking::act::ASEvents mASEvents;
};
KSYS_CHECK_SIZE_NX150(SeqPunchByASEvent, 0xa0);

}  // namespace uking::action
