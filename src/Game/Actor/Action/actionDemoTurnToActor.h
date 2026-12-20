#pragma once

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionTurnToActor.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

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

/// Turns the actor towards the actor named by its "ActorName"/"UniqueName" parameters and warps
/// it into place before the turn starts.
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
    sead::Matrix34f getRootMtxMaybe() override;

    // dynamic_param at offset 0x60
    sead::SafeString mActorName_d{};
    // dynamic_param at offset 0x70
    sead::SafeString mUniqueName_d{};
    /// Link to the actor that was found from the parameters above.
    /* 0x80 */ ksys::act::BaseProcLink mLink{};
    /// Transform that the actor is warped to in enter_(): its up axis is kept, its rotation base
    /// points towards the linked actor and its translation is the actor's own position.
    /* 0x90 */ sead::Matrix34f mMtx;
};
KSYS_CHECK_SIZE_NX150(DemoTurnToActor, 0xc0);

}  // namespace uking::action
