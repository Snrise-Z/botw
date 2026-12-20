#pragma once

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace ksys::as {
class ASList;
}  // namespace ksys::as

namespace uking::action {

/// Base class for the actions that turn an actor towards another actor. The target is provided by
/// the subclasses through the virtual getters below.
class TurnToActorBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(TurnToActorBase, ksys::act::ai::Action)
public:
    explicit TurnToActorBase(const InitArg& arg);
    ~TurnToActorBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Applies the animation-driven motion of @a as_list to @a actor.
    virtual void applyAnimDrivenMotion(ksys::as::ASList* as_list, ksys::act::Actor* actor);
    /// Returns the root transform of the actor the action turns to; the translation is used to
    /// aim the actor. Returns a zero matrix if there is no such actor.
    virtual sead::Matrix34f getRootMtxMaybe();
    /// Returns the current frame of the animation that is playing.
    virtual f32 getASFrame();
    /// Returns the slot of the animation sequence that the action plays.
    virtual s32 getASSlot();
    /// Returns the sequence bank of the animation sequence that the action plays.
    virtual s32 getSequenceBank();
    /// Returns whether playing the same animation again should be ignored.
    virtual bool isIgnoreSame();
    /// Returns the name of the animation the action plays.
    virtual const sead::SafeString& getASName();
};

}  // namespace uking::action
