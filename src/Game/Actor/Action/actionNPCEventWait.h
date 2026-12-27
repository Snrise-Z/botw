#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NPCEventWait : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCEventWait, ksys::act::ai::Action)
public:
    explicit NPCEventWait(const InitArg& arg);
    ~NPCEventWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /* 0x1c */ f32 mWaitFrames = 0.0f;
    /* 0x20 */ sead::FixedSafeString<32> mPreviousEmotion;
};
KSYS_CHECK_SIZE_NX150(NPCEventWait, 0x58);

}  // namespace uking::action
