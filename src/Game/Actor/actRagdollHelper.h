#pragma once

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

namespace uking::act {

class RagdollHelper;

/// Computes the world matrix of the ragdoll bone `name`, with its Y axis aligned to the ground.
void getRagdollBoneMtxAlignedToGround(RagdollHelper* helper, sead::Matrix34f* out_mtx,
                                      const sead::SafeString& name);

/// Returns whether the ragdoll controlled by @a helper is fully active.
bool isFullRagdollActive(RagdollHelper* helper);

/// Returns whether the ragdoll controlled by @a helper has come to rest.
bool isRagdollAtRest(RagdollHelper* helper);

/// Starts the full ragdoll controlled by @a helper.
/// The body (0x71006ed484) has not been decompiled yet; only its signature is known.
void startFullRagdoll(RagdollHelper* helper);

/// Ends the ragdoll controlled by @a helper and restores the actor's normal state.
void endRagdoll(RagdollHelper* helper);

}  // namespace uking::act
