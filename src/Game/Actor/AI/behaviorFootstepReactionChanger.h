#pragma once

#include "KingSystem/ActorSystem/Reaction/actReactionTypes.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class FootstepReactionChanger : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(FootstepReactionChanger, ksys::act::ai::Behavior)
public:
    explicit FootstepReactionChanger(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const s32* mChangeDuration{};
    /* 0x30 */ sead::SafeString mReactionTypeName;
    /* 0x40 */ sead::SafeString mScaleTypeName;
    /* 0x50 */ ksys::reaction::ReactionType mReactionType{ksys::reaction::ReactionType::Default};
    /* 0x54 */ ksys::reaction::ScaleType mScaleType{ksys::reaction::ScaleType::Normal};
};
KSYS_CHECK_SIZE_NX150(FootstepReactionChanger, 0x58);

}  // namespace uking::behavior
