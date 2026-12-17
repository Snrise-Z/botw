#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/System/Timer.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace ksys::map {
class Object;
}

namespace ksys::phys {
class FixedCs;
}

namespace uking::action {

class FixedMagneStick : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(FixedMagneStick, ksys::act::ai::Action)
public:
    explicit FixedMagneStick(const InitArg& arg);
    ~FixedMagneStick() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Returns the next map object linked to @a actor whose actor has the given @a tag, starting
    /// the search at @a index. The index of the matching object is written back to @a index.
    ksys::map::Object* findLinkedActorWithTag(ksys::act::Actor* actor, ksys::act::Tag tag,
                                              s32* index);

protected:
    void calc_() override;

    /// Creates the constraint that attaches this actor to the linked actor (vtable slot 0x100).
    virtual void createConstraint(sead::Heap* heap);
    /// Attaches this actor to the nearest linked actor that has the acceptor tag, and returns
    /// whether the attach succeeded (vtable slot 0x108).
    virtual bool tryAttachToNearestActor();
    /// Sets the pivot transform of the constraint from the two actors' up axes (vtable slot
    /// 0x110).
    virtual void setupConstraintPivot(f32 half_height,
                                      const ksys::act::ActorLinkConstDataAccess& accessor);

    // map_unit_param at offset 0x20
    const float* mGrabbedMagneReleaseTime_m{};
    // aitree_variable at offset 0x28
    float* mMagneStickLength_a{};
    // aitree_variable at offset 0x30
    bool* mIsTargetFixedAcceptor_a{};
    /// The constraint that attaches this actor to the linked actor.
    /* 0x38 */ ksys::phys::FixedCs* mConstraint{};
    /// Counts up to the grabbed magne release time.
    /* 0x40 */ ksys::Timer mTimer;
    /// The grabbed magne release time in seconds.
    /* 0x4c */ f32 mReleaseTime{};
    /// Damping of the main rigid body, saved so that it can be restored on release.
    /* 0x50 */ f32 mLinearDamping{};
    /* 0x54 */ f32 mAngularDamping{};
    /// Set once the magnesis grab has been released and the body has been restored.
    /* 0x58 */ bool mIsReleased{};
    /// Set once tryAttachToNearestActor has run.
    /* 0x59 */ bool mIsAttached{};
};
KSYS_CHECK_SIZE_NX150(FixedMagneStick, 0x60);

}  // namespace uking::action
