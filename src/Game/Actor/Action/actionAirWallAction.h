#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::action {

class AirWallAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AirWallAction, ksys::act::ai::Action)
public:
    explicit AirWallAction(const InitArg& arg);

protected:
    void calc_() override;
};

/// Returns whether @a body belongs to the player or to the mount the player is riding.
/// @param accessor unused by the original implementation.
bool isBodyOwnedByPlayerOrMount(ksys::act::ActorLinkConstDataAccess* accessor,
                                ksys::phys::RigidBody* body);

}  // namespace uking::action
