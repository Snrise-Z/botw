#pragma once

#include "Game/Actor/Action/actionEventFade.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EventFadeIn : public EventFade {
    SEAD_RTTI_OVERRIDE(EventFadeIn, EventFade)
public:
    explicit EventFadeIn(const InitArg& arg);
    ~EventFadeIn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    // Selects the regular fade screen rather than the demo fade screen.
    bool mUseRegularFade = false;
};
KSYS_CHECK_SIZE_NX150(EventFadeIn, 0x48);

}  // namespace uking::action
