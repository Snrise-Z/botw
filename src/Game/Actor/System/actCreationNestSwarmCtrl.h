#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// State shared by the nest AIs that spawn and manage an insect swarm. The functions below
/// initialise, update and tear the control block down; the nest AI owns it as a member.
struct CreationNestSwarmCtrl {
    ksys::act::Actor* mActor;  // 0x00
    /// Radius around the nest that targets have to enter before the swarm attacks.
    f32 mTargetEscapedRadius;  // 0x08
    bool mIsActive;            // 0x0c
    /// Set once the nest has been broken off the tree.
    bool mIsBreakOff;      // 0x0d
    u8 _0e[0x128 - 0x0e];  // 0x0e
};
KSYS_CHECK_SIZE_NX150(CreationNestSwarmCtrl, 0x128);

void initCreationNestSwarmCtrl(CreationNestSwarmCtrl* ctrl, ksys::act::Actor* actor);
void destroyCreationNestSwarmCtrl(CreationNestSwarmCtrl* ctrl);
bool createNestSwarmActor(CreationNestSwarmCtrl* ctrl, sead::Heap* heap,
                          const sead::SafeString& name, bool has_map_object);
void resetNestSwarmOnEnter(CreationNestSwarmCtrl* ctrl);
void calcNestSwarm(CreationNestSwarmCtrl* ctrl);
void leaveNestSwarmCtrl(CreationNestSwarmCtrl* ctrl);
void findNearestBeeTargetAndAttack(CreationNestSwarmCtrl* ctrl);
void sendNestSwarmReturnMessageMaybe(CreationNestSwarmCtrl* ctrl, bool x);

/// Default actor name the swarm spawns; the callers fall back to the nest's own name when it is
/// empty.
extern sead::SafeString cNestSwarmActorName;

}  // namespace uking::act
