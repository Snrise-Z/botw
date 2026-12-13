#pragma once

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

namespace uking::act {

class RagdollHelper;

/// Computes the world matrix of the ragdoll bone `name`, with its Y axis aligned to the ground.
void getRagdollBoneMtxAlignedToGround(RagdollHelper* helper, sead::Matrix34f* out_mtx,
                                      const sead::SafeString& name);

}  // namespace uking::act
