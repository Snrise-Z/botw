#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/actActorUnitList.h"

namespace uking::act {

/// Copies a source bone's world transform to another bone of the same actor.
class BonePairLink : public ActorUnit {
    SEAD_RTTI_OVERRIDE(BonePairLink, ActorUnit)
public:
    BonePairLink();
    ~BonePairLink() override;

    /// A registered link cannot be rebound. Both names are retained even if lookup fails.
    bool bindByNames(ksys::act::Actor* actor, const sead::SafeString& destination,
                     const sead::SafeString& source);
    void calc(ksys::act::Actor* actor) override;

private:
    /* 0x20 */ sead::SafeString mDestinationName;
    /* 0x30 */ gsys::BoneAccessKeyEx mDestination;
    /* 0x68 */ sead::SafeString mSourceName;
    /* 0x78 */ gsys::BoneAccessKeyEx mSource;
};
KSYS_CHECK_SIZE_NX150(BonePairLink, 0xb0);

}  // namespace uking::act
