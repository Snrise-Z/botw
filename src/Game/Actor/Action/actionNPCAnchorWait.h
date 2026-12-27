#pragma once

#include "Game/Actor/Action/actionMessageSenderHorseRideTurn.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::act {
class NPC;
}

namespace uking::action {

class NPCAnchorWait : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCAnchorWait, ksys::act::ai::Action)
public:
    explicit NPCAnchorWait(const InitArg& arg);
    ~NPCAnchorWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    virtual const char* getASName();

    // dynamic_param at offset 0x20
    bool* mIsRainAnchor_d{};
    // dynamic_param at offset 0x28
    bool* mIsStartSameAS_d{};
    // dynamic_param at offset 0x30
    sead::SafeString mASName_d{};

private:
    /* 0x40 */ act::NPC* mNPC = nullptr;
    /* 0x48 */ bool mSentHorseTurn = false;
    /* 0x50 */ MessageSenderHorseRideTurn::Data mHorseTurn;
};
KSYS_CHECK_SIZE_NX150(NPCAnchorWait, 0xa0);

}  // namespace uking::action
