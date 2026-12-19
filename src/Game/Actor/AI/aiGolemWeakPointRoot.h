#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/AI/aiMessageReceiverDropOre.h"
#include "Game/Actor/AI/aiWeakPointRoot.h"
#include "Game/Actor/System/actTgtHitFilter.h"
#include "Game/Actor/System/actTgtHitFilterCallback.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

/// Returns the name of a randomly chosen drop from @a accessor's "Milestone" drop table, or the
/// empty string if the actor has no drop table.
/// The body (0x7100d15f1c) has not been decompiled yet; only its signature is known.
const sead::SafeString& golemWeakPointGetOneDrop(ksys::act::ActorLinkConstDataAccess& accessor,
                                                 const sead::SafeString& table_name);

namespace uking::ai {

class GolemWeakPointRoot : public WeakPointRoot {
    SEAD_RTTI_OVERRIDE(GolemWeakPointRoot, WeakPointRoot)
public:
    explicit GolemWeakPointRoot(const InitArg& arg);
    ~GolemWeakPointRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void loadParams_() override;

    /// Vetoes hits on a sister weak point that have already been hit by the same attack.
    class ContactFilter : public uking::act::TgtHitFilterCallback {
    public:
        bool invoke(const sead::Vector3f& position, const sead::Vector3f& direction,
                    const ksys::phys::MaterialMask& material_mask_a,
                    const ksys::phys::MaterialMask& material_mask_b, ksys::phys::RigidBody* body_a,
                    ksys::phys::RigidBody* body_b, uking::act::AtkSensor* attack_sensor,
                    uking::act::TgtSensor* target_sensor) override;
    };
    KSYS_CHECK_SIZE_NX150(ContactFilter, 0x8);

protected:
    /// Creates the three ore actors that the weak point drops when it is hit.
    virtual bool createMilestoneDropActors();
    /// Deletes the ore actors that are still asleep.
    virtual void deleteSleepingMilestoneDropActors();
    /// Places the ore actor at @a index at the transform @a mtx.
    virtual void placeMilestoneDropActor(s32 index, const sead::Matrix34f& mtx);

    /// The ore actors that this weak point can drop.
    /* 0x180 */ ksys::act::BaseProcLink mMilestoneDropActorLinks[3];
    /// Receives the message the golem sends when one of its weak points is hit.
    /* 0x1b0 */ MessageReceiverDropOre mDropOreReceiver;
    /// Position the next dropped ore actor is placed at.
    /* 0x1e8 */ sead::Vector3f mDropPos;
    /// Number of ore actors that have been placed so far.
    /* 0x1f4 */ s32 mDropActorIdx{};
    /* 0x1f8 */ ContactFilter mContactFilter;
    /// Entry that attaches mContactFilter to this actor's target sensor.
    /* 0x200 */ uking::act::TgtHitFilter mTgtHitFilter;
};
KSYS_CHECK_SIZE_NX150(GolemWeakPointRoot, 0x220);

}  // namespace uking::ai
