#pragma once

#include "Game/Actor/AI/aiSimpleLiftable.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys {
class Message;
}  // namespace ksys

namespace uking::ai {

class PlayASSwitch : public SimpleLiftable {
    SEAD_RTTI_OVERRIDE(PlayASSwitch, SimpleLiftable)
public:
    explicit PlayASSwitch(const InitArg& arg);
    ~PlayASSwitch() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    // static_param at offset 0xc8
    const bool* mIsIgnoreSameOnAS_s{};
    // static_param at offset 0xd0
    const bool* mIsIgnoreSameOffAS_s{};
    // static_param at offset 0xd8
    sead::SafeString mOnAS_s{};
    // static_param at offset 0xe8
    sead::SafeString mOffAS_s{};
    // 0xf8: set when the actor received the message telling it that it was heard; the next
    // calculation then plays the "on" animation instead of the "off" one.
    bool mIsOnAS{};
};
KSYS_CHECK_SIZE_NX150(PlayASSwitch, 0x100);

}  // namespace uking::ai
