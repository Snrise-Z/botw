#pragma once

#include <container/seadListImpl.h>
#include "Game/Actor/System/actTgtHitFilter.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The user tag attached to a target's hit detection rigid body. It describes which attacks the
/// target accepts and keeps a list of hit filters that can veto hits.
class TgtSensor : public ksys::act::PhysicsUserTag {
    SEAD_RTTI_OVERRIDE(TgtSensor, ksys::act::PhysicsUserTag)
public:
    explicit TgtSensor(ksys::act::Actor* actor);
    ~TgtSensor() override;

    /// The list of hit filters that are currently attached to the sensor.
    class HitFilterList : public sead::ListImpl {
    public:
        void pushBack(TgtHitFilter* filter) { sead::ListImpl::pushBack(filter); }
        void erase(TgtHitFilter* filter) { sead::ListImpl::erase(filter); }

        sead::ListNode* first() const { return mStartEnd.next(); }
        sead::ListNode* endNode() const { return const_cast<sead::ListNode*>(&mStartEnd); }
    };
    KSYS_CHECK_SIZE_NX150(HitFilterList, 0x18);

    /// Bit mask of the attack types the target accepts.
    /* 0x18 */ u32 mAttackTypeMask = 0x1f01f;
    /// The sensor group; 0xffff means "not assigned". See setTgtSensorGroup16.
    /* 0x1c */ u16 mGroup = 0xffff;
    /// The hit filters attached to this sensor.
    /* 0x20 */ HitFilterList mHitFilters;
    /// Whether the target's rigid bodies currently use the sensor-query-only contact layer.
    /// Cleared by restoreTgtBodyContactLayer once the layers from the actor parameters are back.
    /* 0x38 */ bool mIsSensorQueryOnly = false;
    /// Never touched by the game code.
    /* 0x39 */ u8 _39[0x50 - 0x39];
};
KSYS_CHECK_SIZE_NX150(TgtSensor, 0x50);

/// Adds @a callback's filter entry to @a actor's target sensor.
void addTgtHitFilter(ksys::act::Actor* actor, TgtHitFilterCallback* callback);
/// Removes @a callback's filter entry from @a actor's target sensor.
void removeTgtHitFilter(ksys::act::Actor* actor, TgtHitFilterCallback* callback);

}  // namespace uking::act
