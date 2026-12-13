#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/System/actMessageSenderEnemyNotice.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

/// Finds the actor's current enemy target and spreads a notice about it to every actor that is
/// linked to the actor and whose unit config name matches the configured tag.
class TargetFindSpreadToTag : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(TargetFindSpreadToTag, ksys::act::ai::Behavior)
public:
    explicit TargetFindSpreadToTag(const InitArg& arg);
    ~TargetFindSpreadToTag() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ sead::SafeString mTagName;
    /* 0x38 */ uking::act::MessageSenderEnemyNotice mSender;
};
KSYS_CHECK_SIZE_NX150(TargetFindSpreadToTag, 0x90);

}  // namespace uking::behavior
