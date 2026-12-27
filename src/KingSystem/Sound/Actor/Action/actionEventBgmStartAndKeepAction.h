#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::snd {

class EventBgmStartAndKeepAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EventBgmStartAndKeepAction, ksys::act::ai::Action)
public:
    explicit EventBgmStartAndKeepAction(const InitArg& arg);
    ~EventBgmStartAndKeepAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    sead::SafeString mBgmName_d{};
    /// An empty event only signals completion after it has had live assets.
    bool mHadLiveAssets = false;
};
KSYS_CHECK_SIZE_NX150(EventBgmStartAndKeepAction, 0x38);

}  // namespace ksys::snd
