#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::act {
class NPC;
}

namespace uking::action {

class NPCWait : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCWait, ksys::act::ai::Action)
public:
    explicit NPCWait(const InitArg& arg);
    ~NPCWait() override;

    virtual sead::SafeString* getASName();

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const bool* mIsIgnoreSameKey_s{};
    // static_param at offset 0x28
    sead::SafeString mASName_s{};
    // 0x38: the actor if it is an NPC, otherwise null
    uking::act::NPC* mNpc{};
};

}  // namespace uking::action
