#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionTurnToActor.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::act {
class BaseProcLink;
}  // namespace ksys::act

namespace uking::action {

/// Links the actor named @a actor_name to @a out_link. If @a unique_name is not empty, the
/// actor whose "UniqueName" parameter matches it is used instead.
/// @param action unused by the original implementation.
void findActorByNameAndUniqueName(ksys::act::ai::ActionBase* action,
                                  ksys::act::BaseProcLink* out_link,
                                  const sead::SafeString& actor_name,
                                  const sead::SafeString& unique_name);

class DemoTurnToActor : public TurnToActor {
    SEAD_RTTI_OVERRIDE(DemoTurnToActor, TurnToActor)
public:
    explicit DemoTurnToActor(const InitArg& arg);
    ~DemoTurnToActor() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x60
    sead::SafeString mActorName_d{};
    // dynamic_param at offset 0x70
    sead::SafeString mUniqueName_d{};
};

}  // namespace uking::action
