#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::act {

/// The Master Cycle Zero actor.
///
/// The original class derives from DynamicActor; while the intermediate actor classes are not
/// decompiled yet, it is declared as a direct Actor subclass. Only the contact callback is
/// decompiled so far; the rest of the actor's interface will be filled in once its own functions
/// are implemented.
class Motorcycle : public ksys::act::Actor {
public:
    /// Registered as a contact point callback for the motorcycle's rigid bodies.
    class ContactCallback : public ksys::phys::ContactPointInfo::ContactCallback {
    public:
        bool invoke(ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
                    const ksys::phys::ContactPointInfo::Event& event) override;
    };
};

}  // namespace uking::act
